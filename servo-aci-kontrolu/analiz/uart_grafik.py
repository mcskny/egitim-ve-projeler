"""Wokwi Logic Analyzer VCD kaydından UART (9600 8N1) çözümü ve sunum grafikleri.

Kullanım: python3 uart_grafik.py wokwi-logic.vcd
Çıktı: uart_mesaj.png (mesajın tamamı), uart_ilk_karakter.png (bit bit ilk karakter)
"""
import sys
import matplotlib.pyplot as plt

plt.rcParams["font.size"] = 10

BAUD = 9600
BIT = 1e9 / BAUD          # bir bitin süresi (ns) ≈ 104 167
INK, INK2, LINE, GRID = "#191919", "#666666", "#257de0", "#e6e6e6"


def vcd_oku(yol):
    olaylar, t = [], 0
    for satir in open(yol):
        satir = satir.strip()
        if satir.startswith("#"):
            t = int(satir[1:])
        elif satir in ("0!", "1!"):
            olaylar.append((t, int(satir[0])))
    return olaylar


def seviye(olaylar, an):
    v = olaylar[0][1]
    for t, s in olaylar:
        if t > an:
            break
        v = s
    return v


def coz(olaylar):
    """Boşta (1) hattan 0'a düşüşü start biti sayar, bitleri ortasından örnekler."""
    cerceveler, an = [], 0
    for t, s in olaylar:
        if s == 0 and t >= an and t > 0 and seviye(olaylar, t - 1) == 1:
            bitler = [seviye(olaylar, t + BIT * (1.5 + i)) for i in range(8)]
            stop = seviye(olaylar, t + BIT * 9.5)
            bayt = sum(b << i for i, b in enumerate(bitler))   # LSB önce
            cerceveler.append((t, bayt, bitler, stop))
            an = t + BIT * 9.5
    return cerceveler


def sinyal(olaylar, bas, son):
    xs, ys = [], []
    v = seviye(olaylar, bas)
    xs.append(bas); ys.append(v)
    for t, s in olaylar:
        if bas < t < son:
            xs += [t, t]; ys += [v, s]; v = s
    xs.append(son); ys.append(v)
    return xs, ys


def eksen(ax):
    for k in ("top", "right"):
        ax.spines[k].set_visible(False)
    ax.spines["left"].set_color(INK2); ax.spines["bottom"].set_color(INK2)
    ax.tick_params(colors=INK2)
    ax.set_yticks([0, 1]); ax.set_ylim(-0.35, 1.55)
    ax.grid(axis="x", color=GRID, lw=0.8)


def karakter(b):
    return {13: "\\r", 10: "\\n"}.get(b, chr(b))


def main(yol):
    ol = vcd_oku(yol)
    cer = coz(ol)
    metin = "".join(karakter(b) for _, b, _, _ in cer)
    print("Çözülen:", metin)
    for t, b, bitler, stop in cer:
        print(f"{t/1e6:8.3f} ms  0x{b:02X}  {karakter(b):>2}  start=0  veri(LSB→MSB)={''.join(map(str,bitler))}  stop={stop}")

    # 1) Mesajın tamamı
    bas, son = cer[0][0] - 3 * BIT, cer[-1][0] + 12 * BIT
    xs, ys = sinyal(ol, bas, son)
    fig, ax = plt.subplots(figsize=(9, 2.4), dpi=200)
    ax.plot([x / 1e6 for x in xs], ys, color=LINE, lw=1.6)
    for t, b, _, _ in cer:
        ax.text((t + 5 * BIT) / 1e6, 1.22, karakter(b), ha="center", color=INK, fontsize=11, family="monospace")
    eksen(ax)
    ax.set_xlabel("Zaman (ms)", color=INK2)
    ax.set_title(f"UART TX (D0), {BAUD} baud 8N1: \"{metin}\"", color=INK, loc="left", fontsize=12)
    fig.tight_layout(); fig.savefig("uart_mesaj.png")

    # 2) İlk karakter, bit bit
    t0, b, bitler, stop = cer[0]
    bas, son = t0 - 1.5 * BIT, t0 + 11 * BIT
    xs, ys = sinyal(ol, bas, son)
    fig, ax = plt.subplots(figsize=(9, 2.9), dpi=200)
    ax.plot([(x - t0) / 1e3 for x in xs], ys, color=LINE, lw=2)
    us = BIT / 1e3
    etiketler = [("Boşta", -1.5, 0, "1")] + [("Start", 0, 1, "0")] + \
        [(f"D{i}", 1 + i, 2 + i, str(v)) for i, v in enumerate(bitler)] + \
        [("Stop", 9, 10, str(stop)), ("Sonraki\nstart", 10, 11, "0")]
    for ad, a, z, v in etiketler:
        ax.axvline(a * us, color=GRID, lw=0.8, zorder=0)
        ax.text((a + z) / 2 * us, 1.38, ad, ha="center", color=INK, fontsize=10)
        ax.text((a + z) / 2 * us, 1.17, v, ha="center", color=INK2, fontsize=11, family="monospace")
    eksen(ax); ax.grid(False)
    ax.set_xlabel("Start bitinden itibaren zaman (µs), 1 bit ≈ 104,2 µs", color=INK2)
    ax.set_title(f"İlk karakter '{karakter(b)}' = 0x{b:02X} = {b:08b}b (veri bitleri hatta LSB önce gelir)",
                 color=INK, loc="left", fontsize=12)
    fig.tight_layout(); fig.savefig("uart_ilk_karakter.png")


if __name__ == "__main__":
    main(sys.argv[1] if len(sys.argv) > 1 else "wokwi-logic.vcd")
