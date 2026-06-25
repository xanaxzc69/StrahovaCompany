# Генерація допоміжних рисунків для звіту: схема БД, архітектура, макети інтерфейсу
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.patches import Rectangle, FancyArrowPatch, FancyBboxPatch
plt.rcParams["font.family"] = "DejaVu Sans"

OUT = "/root/work/StrahovaCompany/docs/"

# ============================================================ 1. Схема БД
def db_schema():
    fig, ax = plt.subplots(figsize=(13, 8), dpi=150)
    ax.set_xlim(0, 100); ax.set_ylim(0, 100); ax.axis("off")
    HDR = "#16a085"; FILL = "#eafaf6"; EDGE = "#0e6b58"

    def table(x, y, w, name, cols):
        lh = 4.4; h = 6 + len(cols)*lh
        ax.add_patch(Rectangle((x, y-6), w, 6, facecolor=HDR, edgecolor=EDGE, lw=1.5, zorder=3))
        ax.text(x+w/2, y-3, name, ha="center", va="center", color="white",
                fontsize=12, fontweight="bold", zorder=4)
        ax.add_patch(Rectangle((x, y-6-len(cols)*lh), w, len(cols)*lh,
                     facecolor=FILL, edgecolor=EDGE, lw=1.5, zorder=3))
        for i, c in enumerate(cols):
            ax.text(x+1.5, y-6-2.4-i*lh, c, ha="left", va="center", fontsize=9, zorder=4)
        return (x, y, w, h)

    users = table(4, 95, 26, "users",
        ["PK id : INTEGER", "username : TEXT", "password_hash : TEXT", "role : TEXT", "full_name : TEXT"])
    clients = table(37, 95, 28, "clients",
        ["PK id : INTEGER", "full_name : TEXT", "phone, email : TEXT", "passport : TEXT",
         "address : TEXT", "birth_date : TEXT"])
    policies = table(37, 52, 28, "policies",
        ["PK id : INTEGER", "policy_number : TEXT", "FK client_id : INTEGER", "type : TEXT",
         "start_date, end_date", "insured_sum, premium : REAL", "p_text/p_int/p_bool/p_real"])
    claims = table(72, 52, 26, "claims",
        ["PK id : INTEGER", "FK policy_id : INTEGER", "claim_date : TEXT", "description : TEXT",
         "amount : REAL", "status : TEXT"])

    # FK звʼязки (1 — багато)
    ax.add_patch(FancyArrowPatch((51, 95-6-6*4.4), (51, 52), arrowstyle="-|>",
                 mutation_scale=18, lw=1.8, color="#c0392b", zorder=2))
    ax.text(52, 40.5, "1 ... ∞", fontsize=9, color="#c0392b")
    ax.add_patch(FancyArrowPatch((65, 45), (72, 45), arrowstyle="-|>",
                 mutation_scale=18, lw=1.8, color="#c0392b", zorder=2))
    ax.text(66, 47, "1 ... ∞", fontsize=9, color="#c0392b")

    ax.text(50, 99, "Схема бази даних (SQLite)", ha="center", fontsize=15, fontweight="bold")
    plt.tight_layout(); plt.savefig(OUT+"db_schema.png", dpi=150, bbox_inches="tight"); plt.close()

# ============================================================ 2. Архітектура
def architecture():
    fig, ax = plt.subplots(figsize=(11, 8), dpi=150)
    ax.set_xlim(0, 100); ax.set_ylim(0, 100); ax.axis("off")

    layers = [
        ("Рівень представлення (UI)", "#2980b9",
         "LoginWindow · RegisterDialog · MainWindow · ClientDialog\nPolicyDialog · ClaimDialog · SettingsDialog · AboutDialog", 74),
        ("Рівень бізнес-логіки (Domain)", "#8e44ad",
         "Person → Client, Employee → Agent, Administrator\nInsurancePolicy → Auto / Health / Property / Life", 50),
        ("Рівень доступу до даних (Data)", "#16a085",
         "DatabaseManager (singleton)  ·  Qt SQL", 26),
        ("Сховище", "#7f8c8d", "База даних SQLite (insurance.db)", 8),
    ]
    for title, color, body, y in layers:
        ax.add_patch(FancyBboxPatch((10, y), 80, 12, boxstyle="round,pad=0.3",
                     facecolor=color, edgecolor="black", lw=1.2, alpha=0.92))
        ax.text(50, y+9, title, ha="center", va="center", color="white",
                fontsize=12, fontweight="bold")
        ax.text(50, y+4, body, ha="center", va="center", color="white", fontsize=9)

    for y0, y1 in [(74, 62), (50, 38), (26, 20)]:
        ax.add_patch(FancyArrowPatch((50, y0), (50, y1), arrowstyle="<|-|>",
                     mutation_scale=18, lw=1.6, color="#333"))

    ax.text(50, 97, "Багаторівнева архітектура застосунку", ha="center",
            fontsize=15, fontweight="bold")
    plt.tight_layout(); plt.savefig(OUT+"architecture.png", dpi=150, bbox_inches="tight"); plt.close()

# ============================================================ 3. Макети інтерфейсу
def win_frame(ax, x, y, w, h, title):
    ax.add_patch(Rectangle((x, y), w, h, facecolor="#f4f6f7", edgecolor="#34495e", lw=1.6, zorder=2))
    ax.add_patch(Rectangle((x, y+h-3.2), w, 3.2, facecolor="#34495e", edgecolor="#34495e", zorder=3))
    ax.text(x+1.5, y+h-1.6, title, color="white", fontsize=9.5, va="center", zorder=4, fontweight="bold")

def field(ax, x, y, w, label, value=""):
    ax.text(x, y+1.6, label, fontsize=8, va="bottom", zorder=4)
    ax.add_patch(Rectangle((x, y-1.6), w, 3, facecolor="white", edgecolor="#95a5a6", lw=1, zorder=3))
    if value: ax.text(x+0.8, y-0.1, value, fontsize=7.5, color="#555", va="center", zorder=4)

def button(ax, x, y, w, label, color="#2980b9"):
    ax.add_patch(FancyBboxPatch((x, y), w, 3.4, boxstyle="round,pad=0.15",
                 facecolor=color, edgecolor="none", zorder=4))
    ax.text(x+w/2, y+1.7, label, ha="center", va="center", color="white", fontsize=7.8, zorder=5)

def mock_login():
    fig, ax = plt.subplots(figsize=(6, 6.6), dpi=150); ax.set_xlim(0,60); ax.set_ylim(0,66); ax.axis("off")
    win_frame(ax, 6, 4, 48, 58, "Вхід — Страхова компанія")
    ax.add_patch(Rectangle((25, 50), 10, 8, facecolor="#2980b9", edgecolor="#1f5c8a", zorder=4))
    ax.text(30, 54, "СК", ha="center", va="center", color="white", fontsize=14, fontweight="bold", zorder=5)
    ax.text(30, 46, "Інформаційна система\n«Страхова компанія»", ha="center", fontsize=9, fontweight="bold", zorder=4)
    field(ax, 12, 38, 36, "Логін:", "admin")
    field(ax, 12, 31, 36, "Пароль:", "••••••••")
    ax.add_patch(Rectangle((12, 26), 2, 2, facecolor="white", edgecolor="#888", zorder=4))
    ax.text(15, 27, "Показати пароль", fontsize=7.5, va="center", zorder=4)
    button(ax, 12, 18, 17, "Увійти"); button(ax, 31, 18, 17, "Реєстрація", "#7f8c8d")
    plt.tight_layout(); plt.savefig(OUT+"ui_login.png", dpi=150, bbox_inches="tight"); plt.close()

def mock_main():
    fig, ax = plt.subplots(figsize=(11, 7), dpi=150); ax.set_xlim(0,110); ax.set_ylim(0,70); ax.axis("off")
    win_frame(ax, 2, 2, 106, 66, "Страхова компанія — admin [Адміністратор]")
    # menu
    ax.add_patch(Rectangle((2, 61.5), 106, 3, facecolor="#ecf0f1", edgecolor="#bdc3c7", zorder=3))
    for i,m in enumerate(["Файл","Дані","Вигляд","Довідка"]):
        ax.text(6+i*12, 63, m, fontsize=8, va="center", zorder=4)
    # toolbar
    ax.add_patch(Rectangle((2, 57.5), 106, 4, facecolor="#f8f9f9", edgecolor="#dde", zorder=3))
    button(ax, 5, 58, 14, "Додати ▾", "#27ae60"); button(ax, 21, 58, 12, "Оновити", "#2980b9")
    button(ax, 35, 58, 10, "Звіт", "#2980b9"); button(ax, 47, 58, 16, "Налаштування", "#2980b9")
    # tabs
    for i,t in enumerate(["Клієнти","Поліси","Випадки","Статистика"]):
        c = "#ffffff" if i==1 else "#d5dbdb"
        ax.add_patch(Rectangle((5+i*16, 53.5), 15.5, 3.6, facecolor=c, edgecolor="#aaa", zorder=3))
        ax.text(5+i*16+7.7, 55.3, t, ha="center", va="center", fontsize=7.8, zorder=4)
    # search
    field(ax, 6, 49, 70, "Пошук:", "живий пошук…")
    # table
    cols = ["ID","Номер","Клієнт","Вид страхування","Сума","Премія"]
    cw = [7,18,22,30,13,12]; x0=6; yt=46
    cx=x0
    for j,c in enumerate(cols):
        ax.add_patch(Rectangle((cx, yt-3), cw[j], 3, facecolor="#34495e", edgecolor="white", zorder=3))
        ax.text(cx+cw[j]/2, yt-1.5, c, ha="center", va="center", color="white", fontsize=7, zorder=4)
        cx+=cw[j]
    rows=[["1","POL-2026..","Іваненко І.","Автострахування (КАСКО)","500000","26500.00"],
          ["2","POL-2026..","Петренко П.","Медичне страхування","200000","11960.00"],
          ["3","POL-2026..","Сидоренко С.","Майнове страхування","1000000","23100.00"],
          ["4","POL-2026..","Коваль К.","Страхування життя","400000","17250.00"]]
    for r,row in enumerate(rows):
        cx=x0; yy=yt-3-(r+1)*3
        for j,val in enumerate(row):
            fc = "#ffffff" if r%2==0 else "#f2f4f4"
            ax.add_patch(Rectangle((cx, yy), cw[j], 3, facecolor=fc, edgecolor="#ddd", zorder=2))
            ax.text(cx+0.8, yy+1.5, val, fontsize=6.6, va="center", zorder=4)
            cx+=cw[j]
    button(ax, 6, 22, 20, "Оформити поліс", "#27ae60"); button(ax, 28, 22, 14, "Видалити", "#c0392b")
    # statusbar
    ax.add_patch(Rectangle((2, 2), 106, 3, facecolor="#ecf0f1", edgecolor="#bdc3c7", zorder=3))
    ax.text(5, 3.5, "Готово", fontsize=7.5, va="center", zorder=4)
    ax.text(105, 3.5, "Користувач: admin | Роль: Адміністратор", fontsize=7.5, va="center", ha="right", zorder=4)
    plt.tight_layout(); plt.savefig(OUT+"ui_main.png", dpi=150, bbox_inches="tight"); plt.close()

def mock_policy():
    fig, ax = plt.subplots(figsize=(6.5, 8), dpi=150); ax.set_xlim(0,62); ax.set_ylim(0,80); ax.axis("off")
    win_frame(ax, 3, 2, 56, 76, "Оформлення страхового полісу")
    field(ax, 8, 70, 46, "Номер полісу:", "POL-20260625-103000")
    field(ax, 8, 63, 46, "Клієнт:", "Іваненко Іван Іванович")
    field(ax, 8, 56, 46, "Вид страхування:", "Автострахування ▾")
    field(ax, 8, 49, 22, "Дата початку:", "2026-06-25")
    field(ax, 32, 49, 22, "Дата завершення:", "2027-06-25")
    field(ax, 8, 42, 46, "Страхова сума:", "500 000.00 грн")
    # param group
    ax.add_patch(Rectangle((8, 22), 46, 16, facecolor="#eef3f7", edgecolor="#aab", lw=1, zorder=2))
    ax.text(9, 36.5, "Параметри страхування", fontsize=8, fontweight="bold", zorder=4)
    field(ax, 11, 30, 40, "Марка авто:", "Toyota Camry")
    field(ax, 11, 25, 18, "Рік випуску:", "2018")
    ax.add_patch(Rectangle((32, 24), 2, 2, facecolor="#2980b9", edgecolor="#888", zorder=4))
    ax.text(35, 25, "КАСКО", fontsize=7.5, va="center", zorder=4)
    ax.text(10, 17, "Премія: 26 500.00 грн  (Автострахування КАСКО)", fontsize=9,
            fontweight="bold", color="#27ae60", zorder=4)
    button(ax, 8, 9, 20, "Розрахувати премію", "#2980b9")
    button(ax, 30, 9, 14, "Оформити", "#27ae60"); button(ax, 45, 9, 9, "Відміна", "#7f8c8d")
    plt.tight_layout(); plt.savefig(OUT+"ui_policy.png", dpi=150, bbox_inches="tight"); plt.close()

db_schema(); architecture(); mock_login(); mock_main(); mock_policy()
print("figures done")
