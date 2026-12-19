# compare.py — JS の答えと C++ の絵を1場面ずつ比べる。ずれた場面は PNG で並べて保存
import sys, struct, zlib
W, H = 160, 240
a = open(sys.argv[1], 'rb').read(); b = open(sys.argv[2], 'rb').read()
names = [l.strip() for l in open(sys.argv[3]) if l.strip() and not l.strip().startswith('#')]
outdir = sys.argv[4] if len(sys.argv) > 4 else None
def png(path, w, h, rgb):
    raw = b''.join(b'\x00' + rgb[y * w * 3:(y + 1) * w * 3] for y in range(h))
    def ch(t, d): return struct.pack('>I', len(d)) + t + d + struct.pack('>I', zlib.crc32(t + d) & 0xffffffff)
    open(path, 'wb').write(b'\x89PNG\r\n\x1a\n' + ch(b'IHDR', struct.pack('>IIBBBBB', w, h, 8, 2, 0, 0, 0)) + ch(b'IDAT', zlib.compress(raw)) + ch(b'IEND', b''))
n = len(a) // (W * H * 3); bad = 0
for i in range(n):
    A = a[i * W * H * 3:(i + 1) * W * H * 3]; B = b[i * W * H * 3:(i + 1) * W * H * 3]
    d = sum(1 for k in range(W * H) if A[k * 3:k * 3 + 3] != B[k * 3:k * 3 + 3])
    if d:
        bad += 1
        print('NG %3d  %5d dots  %s' % (i, d, names[i]))
        if outdir:
            row = bytearray()
            for y in range(H):
                for x in range(W): row += A[(y * W + x) * 3:(y * W + x) * 3 + 3]
                for x in range(W): row += B[(y * W + x) * 3:(y * W + x) * 3 + 3]
                for x in range(W):
                    k = (y * W + x) * 3
                    row += b'\xff\x00\x00' if A[k:k + 3] != B[k:k + 3] else bytes(v // 3 for v in A[k:k + 3])
            png('%s/ng_%03d.png' % (outdir, i), W * 3, H, bytes(row))
print('%d / %d scenes match' % (n - bad, n))
