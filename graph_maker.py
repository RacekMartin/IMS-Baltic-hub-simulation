import os
import pandas as pd
import matplotlib.pyplot as plt
import numpy as np

CSV_SOUBOR = "experimenty_clo.csv"
VYSTUPNI_SLOZKA = "grafy_clo"
os.makedirs(VYSTUPNI_SLOZKA, exist_ok=True)

df = pd.read_csv(CSV_SOUBOR, sep=";")

# popisky s diakritikou, v CSV jsou bez ni
POPISKY_SCENARU = {
    "01_Zakladni_EU_prumer": "Průměr EU",
    "02_Mirne_zprisneni": "Mírné zpřísnění",
    "03_Zvysene_kontroly": "Zvýšené kontroly",
    "04_Stredni_restrikce": "Střední restrikce",
    "05_Vysoke_restrikce": "Vysoké restrikce",
    "06_Kriticke_restrikce": "Kritické restrikce",
}
nazvy_scenaru = [
    POPISKY_SCENARU.get(row["scenar"], row["scenar"].split("_", 1)[1].replace("_", " "))
    for _, row in df.iterrows()
]
x = np.arange(len(df))

BARVA_PRIMARNI = "#1E3A5F"
BARVA_SEKUNDARNI = "#7A8B99"
BARVA_AKCENT = "#B84A39"

plt.rcParams.update({
    "font.size": 10,
    "axes.titlesize": 12,
    "axes.titleweight": "bold",
    "axes.labelsize": 10,
    "axes.grid": True,
    "grid.alpha": 0.3,
    "grid.linestyle": "--",
    "figure.facecolor": "white",
    "axes.facecolor": "white",
    "axes.edgecolor": "#CCCCCC"
})

# Graf 1: doba celniho rizeni a dwell time
fig, ax = plt.subplots(figsize=(10, 5.2))

sirka = 0.36
b1 = ax.bar(x - sirka/2, df["prum_celni_cas_h"], width=sirka, label="Průměrná doba celního řízení [h]",
            color=BARVA_SEKUNDARNI, edgecolor="#333333", linewidth=0.5)
b2 = ax.bar(x + sirka/2, df["prum_dwell_time_h"], width=sirka, label="Celkový průměrný dwell time [h]",
            color=BARVA_PRIMARNI, edgecolor="#333333", linewidth=0.5)

for bar in b1:
    h = bar.get_height()
    ax.annotate(f"{h:.1f} h", xy=(bar.get_x() + bar.get_width()/2, h), xytext=(0, 3),
                textcoords="offset points", ha="center", va="bottom", fontsize=8.5, color="#4A5568")
for bar in b2:
    h = bar.get_height()
    ax.annotate(f"{h:.1f} h", xy=(bar.get_x() + bar.get_width()/2, h), xytext=(0, 3),
                textcoords="offset points", ha="center", va="bottom", fontsize=8.5, color=BARVA_PRIMARNI, fontweight="bold")

ax.set_title("Vliv zpřísnění celních kontrol na dobu celního odbavení a celkový dwell time")
ax.set_ylabel("Čas [hodiny]")
ax.set_xticks(x)
ax.set_xticklabels(nazvy_scenaru, rotation=18, ha="right")
ax.set_ylim(0, max(df["prum_dwell_time_h"]) * 1.16)
ax.legend(loc="upper left", frameon=True, facecolor="white", edgecolor="#CCCCCC")

plt.tight_layout()
plt.savefig(f"{VYSTUPNI_SLOZKA}/01_celni_doba_a_dwell_time.png", dpi=300)
plt.close()

# Graf 2: zaplneni plochy a cas nad 80 %
fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(13, 5))

ax1.plot(x, df["max_plocha_pct"], marker="s", linewidth=1.8, linestyle="--", color=BARVA_SEKUNDARNI, label="Maximální zaplnění plochy [%]")
ax1.plot(x, df["prum_plocha_pct"], marker="o", linewidth=2.4, color=BARVA_PRIMARNI, label="Průměrné zaplnění plochy [%]")
ax1.axhline(80, color=BARVA_AKCENT, linestyle=":", linewidth=1.4, label="Kritický práh reshufflingu (80 %)")

for i, (prum, mx) in enumerate(zip(df["prum_plocha_pct"], df["max_plocha_pct"])):
    ax1.annotate(f"{prum:.1f}%", (x[i], prum), xytext=(0, -14), textcoords="offset points", ha="center", fontsize=8.5, color=BARVA_PRIMARNI, fontweight="bold")
    ax1.annotate(f"{mx:.1f}%", (x[i], mx), xytext=(0, 6), textcoords="offset points", ha="center", fontsize=8.5, color="#4A5568")

ax1.set_title("Využití kapacity skladové plochy")
ax1.set_ylabel("Zaplnění plochy [%]")
ax1.set_xticks(x)
ax1.set_xticklabels(nazvy_scenaru, rotation=20, ha="right")
ax1.set_ylim(35, 95)  # data 41-89 %, uzsi osa je citelnejsi
ax1.legend(loc="center", frameon=True, facecolor="white", edgecolor="#CCCCCC")

bars_k = ax2.bar(x, df["cas_nad_80_pct"], color=BARVA_PRIMARNI, edgecolor="#333333", linewidth=0.5, width=0.52)

for bar, hod in zip(bars_k, df["hodin_nad_80"]):
    h = bar.get_height()
    ax2.annotate(f"{h:.2f} %\n({hod:.0f} h)", xy=(bar.get_x() + bar.get_width()/2, h), xytext=(0, 4),
                 textcoords="offset points", ha="center", va="bottom", fontsize=8.5, color=BARVA_PRIMARNI, fontweight="bold")

ax2.set_title("Podíl času v kritickém režimu (zaplnění plochy > 80 %)")
ax2.set_ylabel("Podíl z celkového času roku [%]")
ax2.set_xticks(x)
ax2.set_xticklabels(nazvy_scenaru, rotation=20, ha="right")
ax2.set_ylim(0, max(df["cas_nad_80_pct"]) * 1.25)

plt.tight_layout()
plt.savefig(f"{VYSTUPNI_SLOZKA}/02_zaplneni_plochy_a_kriticky_rezim.png", dpi=300)
plt.close()

# Graf 3: obrat lodi a blokovani
fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(13, 5))

ax1.plot(x, df["prum_obrat_ocean_h"], marker="o", linewidth=2.4, color=BARVA_PRIMARNI, label="Oceánská loď (prům. obrat [h])")
ax1.plot(x, df["prum_obrat_feeder_h"], marker="^", linewidth=2.2, linestyle="--", color=BARVA_SEKUNDARNI, label="Feeder (prům. obrat [h])")

for i, (oc, fe) in enumerate(zip(df["prum_obrat_ocean_h"], df["prum_obrat_feeder_h"])):
    ax1.annotate(f"{oc:.2f} h", (x[i], oc), xytext=(0, 6), textcoords="offset points", ha="center", fontsize=8.5, color=BARVA_PRIMARNI, fontweight="bold")
    ax1.annotate(f"{fe:.2f} h", (x[i], fe), xytext=(0, 6), textcoords="offset points", ha="center", fontsize=8.5, color="#4A5568")

ax1.set_title("Průměrná doba obratu lodí v přístavu")
ax1.set_ylabel("Čas [hodiny]")
ax1.set_xticks(x)
ax1.set_xticklabels(nazvy_scenaru, rotation=20, ha="right")
ax1.set_ylim(0, max(df["prum_obrat_ocean_h"]) * 1.18)
ax1.legend(loc="center left", frameon=True, facecolor="white", edgecolor="#CCCCCC")

b_rejda = ax2.bar(x - sirka/2, df["prum_cekani_rejda_h"], width=sirka, label="Čekání na kotviště na rejdě [h]",
                  color=BARVA_PRIMARNI, edgecolor="#333333", linewidth=0.5)
b_blok = ax2.bar(x + sirka/2, df["prum_blokovani_plochou_h"], width=sirka, label="Blokování vykládky plnou plochou [h]",
                 color=BARVA_AKCENT, edgecolor="#333333", linewidth=0.5)

for bar in b_rejda:
    h = bar.get_height()
    ax2.annotate(f"{h:.2f} h", xy=(bar.get_x() + bar.get_width()/2, h), xytext=(0, 3),
                 textcoords="offset points", ha="center", va="bottom", fontsize=8, color=BARVA_PRIMARNI, fontweight="bold")
for bar in b_blok:
    h = bar.get_height()
    ax2.annotate(f"{h:.2f} h", xy=(bar.get_x() + bar.get_width()/2, h), xytext=(8, 3),
                 textcoords="offset points", ha="center", va="bottom", fontsize=8, color=BARVA_AKCENT, fontweight="bold")

ax2.set_title("Zpětné blokování námořní části terminálu")
ax2.set_ylabel("Průměrné zdržení lodi [hodiny]")
ax2.set_xticks(x)
ax2.set_xticklabels(nazvy_scenaru, rotation=20, ha="right")
ax2.set_ylim(0, max(df["prum_cekani_rejda_h"]) * 1.22)
ax2.legend(loc="upper left", frameon=True, facecolor="white", edgecolor="#CCCCCC")

plt.tight_layout()
plt.savefig(f"{VYSTUPNI_SLOZKA}/03_dopad_na_lode_a_blokovani.png", dpi=300)
plt.close()

# Graf 4: prehled
fig, axs = plt.subplots(2, 2, figsize=(13, 8.8))

axs[0, 0].plot(x, df["prum_dwell_time_h"], marker="o", color=BARVA_PRIMARNI, linewidth=2.4)
axs[0, 0].set_title("Průměrný dwell time [h]")
axs[0, 0].set_ylabel("Hodiny")

axs[0, 1].bar(x, df["cas_nad_80_pct"], color=BARVA_PRIMARNI, edgecolor="#333333", linewidth=0.5, width=0.52)
axs[0, 1].set_title("Čas v kritickém režimu nad 80 % plochy [%]")
axs[0, 1].set_ylabel("Podíl roku [%]")

axs[1, 0].bar(x, df["prum_blokovani_plochou_h"], color=BARVA_AKCENT, edgecolor="#333333", linewidth=0.5, width=0.52)
axs[1, 0].set_title("Průměrné blokování lodi plnou plochou [h]")
axs[1, 0].set_ylabel("Hodiny")

ax_twin = axs[1, 1].twinx()
l1 = axs[1, 1].plot(x, df["prum_cekani_rejda_h"], marker="o", color=BARVA_PRIMARNI, linewidth=2.4, label="Prům. čekání na rejdě [h]")
l2 = ax_twin.plot(x, df["max_fronta_rejda"], marker="s", linestyle="--", color=BARVA_SEKUNDARNI, linewidth=2, label="Max. délka fronty na rejdě [lodě]")
axs[1, 1].set_title("Kongesce na rejdě (čekání a max. fronta)")
axs[1, 1].set_ylabel("Čekání [h]", color=BARVA_PRIMARNI)
ax_twin.set_ylabel("Max. počet lodí", color="#4A5568")
ax_twin.grid(False)

lines = l1 + l2
labels = [l.get_label() for l in lines]
axs[1, 1].legend(lines, labels, loc="upper left", frameon=True, facecolor="white", edgecolor="#CCCCCC")

for ax in axs.flat:
    ax.set_xticks(x)
    ax.set_xticklabels(nazvy_scenaru, rotation=22, ha="right")

plt.suptitle("Dopad zpřísnění celních restrikcí na provoz terminálu Baltic Hub", fontsize=14, fontweight="bold", y=0.99)
plt.tight_layout()
plt.savefig(f"{VYSTUPNI_SLOZKA}/04_prehled_vsech_metrik.png", dpi=300)
plt.close()

print(f"Hotovo, grafy v '{VYSTUPNI_SLOZKA}'.")
