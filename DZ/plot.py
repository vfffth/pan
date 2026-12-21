import csv
import matplotlib.pyplot as plt

def load_csv(filename):
    t = list()
    h = list()
    v = list()
    f = list()
    with open(filename, "r", encoding="utf-8") as file:
        reader = csv.DictReader(file)
        for row in reader:
            t.append(float(row["time_s"]))
            h.append(float(row["altitude_m"]))
            v.append(float(row["velocity_kmh"]))
            f.append(float(row["fuel_kg"]))
    return t, h, v, f

t1, h1, v1, f1 = load_csv("il76_min_time.csv")
t2, h2, v2, f2 = load_csv("il76_min_fuel.csv")

fig, ((ax1, ax2), (ax3, ax4)) = plt.subplots(2, 2, figsize=(13, 8))
fig.suptitle("Оптимальные траектории Ил-76 (Вариант 9)", fontsize=14)

ax1.plot(t1, h1, color="red", linewidth=2, label="Min время")
ax1.plot(t2, h2, color="blue", linestyle="--", linewidth=2, label="Min топливо")
ax1.set_title("Высота полета H(t)")
ax1.set_xlabel("t, с")
ax1.set_ylabel("H, м")
ax1.grid(True)
ax1.legend()

ax2.plot(t1, v1, color="red", linewidth=2, label="Min время")
ax2.plot(t2, v2, color="blue", linestyle="--", linewidth=2, label="Min топливо")
ax2.set_title("Скорость полета V(t)")
ax2.set_xlabel("t, с")
ax2.set_ylabel("V, км/ч")
ax2.grid(True)
ax2.legend()

ax3.plot(v1, h1, color="red", linewidth=2, label="Min время")
ax3.plot(v2, h2, color="blue", linestyle="--", linewidth=2, label="Min топливо")
ax3.set_title("Программа набора и разгона H(V)")
ax3.set_xlabel("V, км/ч")
ax3.set_ylabel("H, м")
ax3.grid(True)
ax3.legend()

ax4.plot(t1, f1, color="red", linewidth=2, label="Min время")
ax4.plot(t2, f2, color="blue", linestyle="--", linewidth=2, label="Min топливо")
ax4.set_title("Расход топлива Gт(t)")
ax4.set_xlabel("t, с")
ax4.set_ylabel("Gт, кг")
ax4.grid(True)
ax4.legend()

plt.tight_layout()
plt.savefig("il76_graphs.png", dpi=150)
plt.show()
