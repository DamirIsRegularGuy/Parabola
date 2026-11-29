#
# Compute the quadratic polynomial f(x) = a*x^2 + b*x + c
# that in points x0, x1, x2 has values y0, y1, y2.
#
var("x0 x1 x2 y0 y1 y2")
var("a b c")
f = a*x^2 + b*x + c
eq0 = (f(x=x0) == y0)
eq1 = (f(x=x1) == y1)
eq2 = (f(x=x2) == y2)
res = solve([eq0, eq1, eq2], [a, b, c])
print(res[0][0])        # The value of a
print(res[0][1])        # The value of b
print(res[0][2])        # The value of c
