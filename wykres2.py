import matplotlib.pyplot as plt
import matplotlib.animation as animation

with open("route_snapshots.txt") as f:
    lines = f.read().splitlines()

# iłść miast
n = int(lines[0])

# współrzędne miast
city_x = []
city_y = []
for i in range(1, n + 1):
    x, y = map(float, lines[i].split())
    city_x.append(x)
    city_y.append(y)

separator = n + 1  

# odczytujemy zdjęcia tras i ich długości
snapshots = []   
lengths = []     

i = separator + 1
while i < len(lines):
    length = float(lines[i])
    route = list(map(int, lines[i + 1].split()))
    lengths.append(length)
    snapshots.append(route)
    i += 2

fig, ax = plt.subplots(figsize=(9, 6))
fig.patch.set_facecolor("#000000")
ax.set_facecolor("#000000")
ax.set_xticks([])
ax.set_yticks([])
for spine in ax.spines.values():
    spine.set_edgecolor("#000000")
ax.set_title('Trasa', color='white', fontsize=12, fontfamily='monospace')

# miasta
ax.scatter(city_x, city_y, color="#f644ff", s=40, zorder=5)

# drogi
route_lines, = ax.plot([], [], color="#f0dc00", linewidth=1.2, zorder=3)

length_text = ax.text(0.02, 0.97, '', transform=ax.transAxes,
                      color='white', fontsize=10, va='top',
                      fontfamily='monospace')

def update(frame):
    route = snapshots[frame]

    xs = [city_x[r] for r in route] + [city_x[route[0]]]
    ys = [city_y[r] for r in route] + [city_y[route[0]]]

    route_lines.set_data(xs, ys)
    length_text.set_text(f'Długość: {lengths[frame]:.0f}')

    return route_lines, length_text

anim = animation.FuncAnimation(
    fig, update,
    frames=len(snapshots),
    interval=1,     
    blit=True
)

plt.tight_layout()
plt.show()
