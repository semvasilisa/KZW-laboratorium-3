import matplotlib.pyplot as plt
import matplotlib.animation as animation
import numpy as np

# odczyt danych z programu cpp
temperatures = []
deltas = []
probs = []

# odczyt danych z pliku
with open("animation_data.txt") as f:
    for line in f:
        t, d, p = map(float, line.split()) # d - na ile nowaa trasa jest dłuższa od aktualnej
        temperatures.append(t)
        deltas.append(d)
        probs.append(p)

# wybieramy co 50 punkt 
step = 50
temperatures = temperatures[::step]
deltas = deltas[::step]
probs = probs[::step]

fig, ax = plt.subplots(figsize=(8, 5))
fig.patch.set_facecolor('#000000')
ax.set_facecolor('#000000')
ax.tick_params(colors='white')
ax.xaxis.label.set_color('white')
ax.yaxis.label.set_color('white')
ax.title.set_color('white')
for spine in ax.spines.values():
    spine.set_edgecolor('#555555')

ax.set_xlim(0, max(deltas) * 1.1)
ax.set_ylim(0, 1.05)
ax.set_xlabel('d (pogorszenie trasy)')
ax.set_ylabel('P(d) — prawdopodobieństwo akceptacji')
ax.set_title('prawdopodobieństwa akceptacji: P(d)')

info_text = ax.text(0.98, 0.95, '', transform=ax.transAxes,
                    color='white', fontsize=10, ha='right', va='top',
                    fontfamily='monospace')

line, = ax.plot([], [], color="#f58439", linewidth=2)
dot, = ax.plot([], [], 'o', color="#000dff", markersize=8)

def update(frame):
    t = temperatures[frame] # frame is current animation frame number 
    
    # wykres prawdopodobieństwa P(d) = e^(-d/t) dla aktualnej temperatury
    d_values = np.linspace(0, max(deltas) * 1.1, 300)
    p_values = np.exp(-d_values / t)
    
    line.set_data(d_values, p_values) # update line data for current temperature
    
    dot.set_data([deltas[frame]], [probs[frame]]) # move the point 
    
    info_text.set_text(f't= {t:.1f}\nd= {deltas[frame]:.1f}\np= {probs[frame]:.3f}')
    
    return line, dot, info_text

anim = animation.FuncAnimation(
    fig, update,
    frames=len(temperatures),
    interval=10,      
    blit=True
)

plt.tight_layout()
plt.show()

