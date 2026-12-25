"""Integer checks for Sections 4 and 6. Python 3.8 or later."""
from math import comb, factorial


def require(condition):
    if not condition:
        raise ArithmeticError("failed inequality or identity")


def exact(x, y):
    q, r = divmod(x, y)
    require(r == 0)
    return q


def layers(d, offset, step, a, z):
    b = d - 1
    L = d * b
    n = (d * a**2 + b**2) * z
    T = (d + 1) * a * b * z
    u = (d + 1) * b**2 * z
    X = exact(2**d - n, L)
    Y = exact(exact(T, b) - offset * X, step)
    Z = exact((d - offset**2) * X - u - 2 * offset * step * Y, step**2)
    counts = [exact(Z - Y, 2), X - Z, exact(Z + Y, 2)]
    require(n > d + 1 and n > u > 0 and T > 0)
    require(2**d - L * sum(counts) == n)
    require(X >= 2**(d//2) + factorial(d).bit_length())
    if d >= 128:
        require(X >= 2**(3*d//4 - 3) + factorial(d).bit_length())
    first = second = 0
    print("d =", d, "offset =", offset)
    for j, k in zip((-1, 0, 1), counts):
        w = exact(d - offset - j * step, 2)
        require(w % 2 == 0 and 0 < w < d)
        r = d - 2*w
        first += r * k
        second += (r*r - d) * k
        layer = exact(comb(d, w) + b * (-1)**(w//2) * comb(d//2, w//2), d)
        B = layer - (L - 1) * 2**(d//2)
        require(0 < 2 * L * k < B)
        print(w, k, k.bit_length()-1, B.bit_length()-1)
    require(b * first == T and -second == u)
    require(d * T**2 == ((d + 1)*n - u)*u)
    c = exact(n - u, 2)
    require(-d*n*(n + b*u) + d**2*T**2 == -4*d*c**2)
    print("n =", n, "c =", c)


print("Columns give weight, orbit count, floor(log2 count), floor(log2 B).")
layers(64, 0, 8, 33554176, 256)
for d in (128, 256):
    h = 2**(d//4)
    layers(d, 0, d//8, h - d*(d-1)//8, h*h//d)
layers(256, 16, 4, 2**44, 2**160 - 65*2**122 + 1280)
print("All twelve layer bounds, count estimates, moments and determinants verified.")
