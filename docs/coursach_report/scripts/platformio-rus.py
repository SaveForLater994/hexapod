import matplotlib.pyplot as plt
import matplotlib.patches as patches

fig, ax = plt.subplots(figsize=(8, 8.2), dpi=300)
ax.set_xlim(0, 100)
ax.set_ylim(0, 102)
ax.axis('off')

plt.rcParams['font.sans-serif'] = 'DejaVu Sans'
plt.rcParams['axes.unicode_minus'] = False

def draw_round_box(x, y, w, h, text, facecolor='#E6E6E6', edgecolor='#333333', textcolor='#000000', fontsize=12, fontweight='normal', lw=1.2, rad=1.5):
    box = patches.FancyBboxPatch((x + rad, y + rad), w - 2*rad, h - 2*rad,
                                 boxstyle=f"round,pad={rad},rounding_size={rad}",
                                 facecolor=facecolor, edgecolor=edgecolor, linewidth=lw)
    ax.add_patch(box)
    ax.text(x + w/2, y + h/2, text, ha='center', va='center', color=textcolor, fontsize=fontsize, fontweight=fontweight)

# 1. Top row
# Left: Command Line Interaction
draw_round_box(1, 82, 29, 18, "Взаимодействие\nчерез командную\nстроку", facecolor='#E8E8E8', edgecolor='#333333', fontsize=11, rad=2.5)
# Smaller person icon top-left
ax.add_patch(patches.Circle((3.6, 98.1), 0.75, facecolor='white', edgecolor='#333333', lw=0.9))
ax.add_patch(patches.Wedge((3.6, 96.1), 1.25, 0, 180, facecolor='white', edgecolor='#333333', lw=0.9))
# Plus box bottom-center
ax.add_patch(patches.Rectangle((14, 82), 3, 2.8, facecolor='white', edgecolor='#333333', lw=1))
ax.text(15.5, 83.4, "+", ha='center', va='center', fontsize=10, fontweight='bold')

# # Center: Cloud
# cloud_circles = [
#     (40, 91, 7.2, 4.7),
#     (48, 94, 8.2, 5.7),
#     (57, 92, 7.7, 5.2),
#     (60, 86, 6.7, 4.2),
#     (50, 85, 9.2, 4.7),
#     (41, 86, 6.7, 4.2)
# ]
# for cx, cy, rx, ry in cloud_circles:
#     ax.add_patch(patches.Ellipse((cx, cy), rx*2, ry*2, facecolor='#3B82C4', edgecolor='#222222', lw=1.2, zorder=2))
# for cx, cy, rx, ry in cloud_circles:
#     ax.add_patch(patches.Ellipse((cx, cy), rx*2 - 0.8, ry*2 - 0.8, facecolor='#3B82C4', edgecolor='none', zorder=3))
# ax.text(49.5, 90, "Облачная\nкомпиляция и CI", ha='center', va='center', color='white', fontsize=11.5, fontweight='bold', zorder=4)

# Right: Integrated Development Environment
draw_round_box(70, 82, 29, 18, "Интегрированная\nсреда разработки\n(IDE)", facecolor='#E8E8E8', edgecolor='#333333', fontsize=11, rad=2.5)
# Smaller person icon top-left
ax.add_patch(patches.Circle((72.6, 98.1), 0.75, facecolor='white', edgecolor='#333333', lw=0.9))
ax.add_patch(patches.Wedge((72.6, 96.1), 1.25, 0, 180, facecolor='white', edgecolor='#333333', lw=0.9))
# Plus box bottom-center
ax.add_patch(patches.Rectangle((83, 82), 3, 2.8, facecolor='white', edgecolor='#333333', lw=1))
ax.text(84.5, 83.4, "+", ha='center', va='center', fontsize=10, fontweight='bold')

# 2. PlatformIO CLI dark bar
draw_round_box(1, 70, 98, 9.5, "Интерфейс командной строки PlatformIO (CLI)", facecolor='#444444', edgecolor='#111111', textcolor='white', fontsize=13.5, fontweight='bold', rad=1.8)
ax.text(7.5, 74.8, "  V\n_@@", ha='center', va='center', color='white', fontsize=10.5, fontweight='bold', family='monospace')

# 3. Main Embedded Development Container
ax.add_patch(patches.Rectangle((1, 21), 98, 46.5, facecolor='#FFFFFF', edgecolor='#222222', lw=1.3))
# Header bar
ax.add_patch(patches.Rectangle((1, 62.5), 98, 5, facecolor='#5B8EC1', edgecolor='#222222', lw=1.3))
ax.text(50, 65, "Разработка для встраиваемых систем", ha='center', va='center', color='white', fontsize=13, fontweight='bold')

# Chevron Left: Own Libraries
verts_left = [
    (8, 60), (33, 60), (27, 52.5), (33, 45), (8, 45), (2, 52.5), (8, 60)
]
ax.add_patch(patches.Polygon(verts_left, closed=True, facecolor='#EAEAEA', edgecolor='#333333', lw=1.1))
ax.text(17.5, 52.5, "Собственные\nбиблиотеки", ha='center', va='center', fontsize=11.5)

# Hexagon Center: Source Code
verts_hex = [
    (40, 60), (59, 60), (67, 52.5), (59, 45), (40, 45), (32, 52.5), (40, 60)
]
ax.add_patch(patches.Polygon(verts_hex, closed=True, facecolor='#666666', edgecolor='#222222', lw=1.2))
ax.text(49.5, 52.5, "Исходный\nкод", ha='center', va='center', color='white', fontsize=13, fontweight='bold')

# Chevron Right: External Libraries
verts_right = [
    (66, 60), (91, 60), (97, 52.5), (91, 45), (66, 45), (72, 52.5), (66, 60)
]
ax.add_patch(patches.Polygon(verts_right, closed=True, facecolor='#EAEAEA', edgecolor='#333333', lw=1.1))
ax.text(81.5, 52.5, "Внешние\nбиблиотеки", ha='center', va='center', fontsize=11.5)

# Green bar: PLATFORMIO.INI
ax.add_patch(patches.Rectangle((3, 35.5), 94, 7.5, facecolor='#88C488', edgecolor='#222222', lw=1.1))
ax.plot([12, 12], [35.5, 43], color='#222222', lw=1.1)
ax.plot([88, 88], [35.5, 43], color='#222222', lw=1.1)
ax.text(50, 39.25, "P L A T F O R M I O . I N I", ha='center', va='center', fontsize=13, fontweight='bold')

# Firmware Builder bar
draw_round_box(3, 25.5, 94, 7.5, "Сборщик микропрограммы", facecolor='#E6E6E6', edgecolor='#333333', fontsize=13, fontweight='bold', rad=1.5)
# Clock icon
ax.add_patch(patches.Circle((92.5, 25.5), 2.8, facecolor='white', edgecolor='#333333', lw=1.1, zorder=5))
ax.add_patch(patches.Circle((92.5, 25.5), 2.3, facecolor='white', edgecolor='#333333', lw=0.7, zorder=6))
ax.plot([92.5, 92.5], [25.5, 27.2], color='#333333', lw=1.1, zorder=7)
ax.plot([92.5, 93.8], [25.5, 25.5], color='#333333', lw=1.1, zorder=7)

# 4. Firmware Uploader gray bar
ax.add_patch(patches.Rectangle((1, 11.5), 98, 7.5, facecolor='#808080', edgecolor='none'))
ax.text(50, 15.25, "Загрузчик микропрограммы", ha='center', va='center', color='white', fontsize=13.5)

# 5. Embedded Boards bottom blue bar
draw_round_box(1, 1, 98, 8.5, "Отладочные платы и микроконтроллеры", facecolor='#6CA0D1', edgecolor='#222222', textcolor='#000000', fontsize=13.5, fontweight='bold', rad=1.8)

def draw_chip(cx, cy):
    ax.add_patch(patches.Rectangle((cx - 1.8, cy - 1.8), 3.6, 3.6, facecolor='#222222', edgecolor='none'))
    for offset in [-1.1, 0, 1.1]:
        ax.plot([cx + offset, cx + offset], [cy + 2.2, cy + 3.0], color='#222222', lw=1.3)
        ax.plot([cx + offset, cx + offset], [cy - 2.2, cy - 3.0], color='#222222', lw=1.3)
        ax.plot([cx - 2.2, cx - 3.0], [cy + offset, cy + offset], color='#222222', lw=1.3)
        ax.plot([cx + 2.2, cx + 3.0], [cy + offset, cy + offset], color='#222222', lw=1.3)

draw_chip(8, 5.25)
draw_chip(92, 5.25)

plt.tight_layout(pad=0.2)
plt.savefig('../media-2/platformio_program_structure_rus.png', dpi=300, bbox_inches='tight', facecolor='white')
print("Saved v2")