"""m2c with C pointer arithmetic. Stock m2c prints offsets added to typed pointers in bytes."""
import contextlib, io, sys
import build
sys.path.append(build.T + '/m2c')
from m2c import translate as T
from m2c.main import main

stock_format, stock_assign = T.BinaryOp.format, T.format_assignment

def pointer(e):
    e = T.late_unwrap(e)
    if isinstance(e, T.AddressOf) and isinstance(e.expr, T.GlobalSymbol) and e.expr.is_string_constant(): return None
    return e if e.type.is_pointer() else None

def fmt_pointer(self, fmt):
    self = self.normalize_for_formatting()
    if self.op not in '+-': return None
    left, right = T.late_unwrap(self.left), T.late_unwrap(self.right)
    lp, rp = pointer(left), pointer(right)
    if lp and rp:
        return f'((s32) {lp.format(fmt)} {self.op} (s32) {rp.format(fmt)})'
    if not lp and not rp or self.op == '-' and rp: return None
    p, n = (left, right) if lp else (right, left)
    target = p.type.get_pointer_target()
    size = target.get_size_bytes() if target else None
    ptr, num = p.format(fmt), n.format(fmt)
    if size == 1: return f'({ptr} {self.op} {num})'
    if size:
        if isinstance(n, T.Literal) and n.value % size == 0:
            return f'({ptr} {self.op} {fmt.format_int(n.value // size)})'
        if isinstance(n, T.BinaryOp) and n.op == '*':
            k = T.late_unwrap(n.right)
            if isinstance(k, T.Literal) and k.value % size == 0:
                i = n.left.format(fmt)
                return f'({ptr} {self.op} {i})' if k.value == size else f'({ptr} {self.op} ({i} * {k.value // size}))'
        return f'(({p.type.format(fmt)}) ((s8 *) {ptr} {self.op} {num}))'
    return f'((s8 *) {ptr} {self.op} {num})'

def format(self, fmt): return fmt_pointer(self, fmt) or stock_format(self, fmt)

def assign(dest, source, fmt):
    s = T.late_unwrap(source)
    if isinstance(s, T.BinaryOp):
        text = fmt_pointer(s, fmt)
        if text: return f'{dest.format(fmt)} = {text[1:-1] if T.balanced_parentheses(text[1:-1]) else text};'
    return stock_assign(dest, source, fmt)

stock_access = T.StructAccess.format
def access(self, fmt):
    # stock m2c drops the access width: `*(&D + i * 4)`
    text, var = stock_access(self, fmt), T.late_unwrap(self.struct_var)
    if text == '*' + var.format(fmt) and (isinstance(var, T.BinaryOp) or not var.type.is_pointer()):
        return f'*({T.Type.ptr(self.type).format(fmt)}) {var.format(fmt)}'
    return text

T.StructAccess.format = access
T.BinaryOp.format = format
T.format_assignment = assign
import m2c.if_statements as I
for mod in (I, T):
    if hasattr(mod, 'format_assignment'): mod.format_assignment = assign

def decompile(path, style):
    out, argv = io.StringIO(), sys.argv
    sys.argv = ['m2c', '-t', 'mipsel-gcc-c', '--valid-syntax', *style, path]
    try:
        with contextlib.redirect_stdout(out), contextlib.redirect_stderr(io.StringIO()): main()
    except SystemExit: pass
    finally: sys.argv = argv
    return out.getvalue()
