# Додаткові рисунки: діаграма прецедентів та макети решти форм
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.patches import Rectangle, FancyBboxPatch, Ellipse, FancyArrowPatch
plt.rcParams["font.family"] = "DejaVu Sans"
OUT = "/root/work/StrahovaCompany/docs/"

# -------------------- Діаграма прецедентів (use-case) --------------------
def usecase():
    fig, ax = plt.subplots(figsize=(13, 9), dpi=150); ax.set_xlim(0,100); ax.set_ylim(0,100); ax.axis("off")
    ax.add_patch(Rectangle((30,6),40,88, fill=False, edgecolor="#888", lw=1.4))
    ax.text(50,91,"Система «Страхова компанія»", ha="center", fontsize=11, color="#555")

    def actor(x,y,name):
        ax.plot([x],[y+3],marker='o',ms=10,color="#2c3e50")
        ax.plot([x,x],[y+2.5,y-1.5],color="#2c3e50",lw=2)
        ax.plot([x-2.5,x+2.5],[y+1,y+1],color="#2c3e50",lw=2)
        ax.plot([x,x-2],[y-1.5,y-5],color="#2c3e50",lw=2)
        ax.plot([x,x+2],[y-1.5,y-5],color="#2c3e50",lw=2)
        ax.text(x,y-7.5,name,ha="center",fontsize=9.5,fontweight="bold")

    def uc(x,y,txt,w=26):
        ax.add_patch(Ellipse((x,y),w,7.5,facecolor="#eaf2f8",edgecolor="#2980b9",lw=1.4,zorder=3))
        ax.text(x,y,txt,ha="center",va="center",fontsize=8.5,zorder=4)
        return (x,y)

    actor(10,60,"Користувач")
    actor(10,30,"Страховий\nагент")
    actor(90,45,"Адміністратор")

    cases=[("Авторизація",50,84),("Перегляд даних",50,74),("Пошук і фільтрація",50,64),
           ("Керування клієнтами",50,54),("Оформлення полісів",50,44),
           ("Реєстрація випадків",50,34),("Формування звітів",50,24),
           ("Налаштування",50,16),("Керування користувачами",50,10)]
    pts={}
    for t,x,y in cases: pts[t]=uc(x,y,t)

    def link(a,b):
        ax.add_patch(FancyArrowPatch(a,b,arrowstyle="-",lw=1.0,color="#7f8c8d",zorder=2))
    # Користувач
    for t in ["Авторизація","Перегляд даних","Пошук і фільтрація","Налаштування"]:
        link((13,59),(pts[t][0]-13,pts[t][1]))
    # Агент (успадковує + редагування)
    for t in ["Керування клієнтами","Оформлення полісів","Реєстрація випадків","Формування звітів"]:
        link((13,30),(pts[t][0]-13,pts[t][1]))
    # Адміністратор
    for t in ["Керування користувачами","Керування клієнтами","Формування звітів","Налаштування"]:
        link((87,45),(pts[t][0]+13,pts[t][1]))

    ax.text(50,97,"Діаграма прецедентів (Use-Case)", ha="center", fontsize=15, fontweight="bold")
    plt.tight_layout(); plt.savefig(OUT+"usecase.png",dpi=150,bbox_inches="tight"); plt.close()

# -------------------- Допоміжні для макетів --------------------
def win_frame(ax,x,y,w,h,title):
    ax.add_patch(Rectangle((x,y),w,h,facecolor="#f4f6f7",edgecolor="#34495e",lw=1.6,zorder=2))
    ax.add_patch(Rectangle((x,y+h-3.2),w,3.2,facecolor="#34495e",zorder=3))
    ax.text(x+1.5,y+h-1.6,title,color="white",fontsize=9.5,va="center",zorder=4,fontweight="bold")
def field(ax,x,y,w,label,value=""):
    ax.text(x,y+1.6,label,fontsize=8,va="bottom",zorder=4)
    ax.add_patch(Rectangle((x,y-1.6),w,3,facecolor="white",edgecolor="#95a5a6",lw=1,zorder=3))
    if value: ax.text(x+0.8,y-0.1,value,fontsize=7.5,color="#555",va="center",zorder=4)
def button(ax,x,y,w,label,color="#2980b9"):
    ax.add_patch(FancyBboxPatch((x,y),w,3.4,boxstyle="round,pad=0.15",facecolor=color,edgecolor="none",zorder=4))
    ax.text(x+w/2,y+1.7,label,ha="center",va="center",color="white",fontsize=7.8,zorder=5)
def check(ax,x,y,label,on=False):
    ax.add_patch(Rectangle((x,y),2,2,facecolor=("#2980b9" if on else "white"),edgecolor="#888",zorder=4))
    ax.text(x+3,y+1,label,fontsize=7.5,va="center",zorder=4)

def mock_register():
    fig,ax=plt.subplots(figsize=(5.5,6),dpi=150); ax.set_xlim(0,55); ax.set_ylim(0,60); ax.axis("off")
    win_frame(ax,4,3,47,54,"Реєстрація користувача")
    field(ax,9,48,38,"Логін:","ivan_agent")
    field(ax,9,41,38,"Пароль:","••••••")
    field(ax,9,34,38,"Підтвердження:","••••••")
    field(ax,9,27,38,"ПІБ:","Іваненко Іван")
    field(ax,9,20,38,"Роль:","Страховий агент ▾")
    button(ax,9,10,22,"Зареєструвати","#27ae60"); button(ax,33,10,14,"Скасувати","#7f8c8d")
    plt.tight_layout(); plt.savefig(OUT+"ui_register.png",dpi=150,bbox_inches="tight"); plt.close()

def mock_client():
    fig,ax=plt.subplots(figsize=(5.5,6),dpi=150); ax.set_xlim(0,55); ax.set_ylim(0,62); ax.axis("off")
    win_frame(ax,4,3,47,56,"Клієнт")
    ax.add_patch(Rectangle((9,16),38,38,facecolor="#eef3f7",edgecolor="#aab",lw=1,zorder=2))
    ax.text(10,52,"Дані клієнта",fontsize=8,fontweight="bold",zorder=4)
    field(ax,12,46,32,"ПІБ *:","Петренко Петро")
    field(ax,12,40,32,"Телефон:","+380501234567")
    field(ax,12,34,32,"E-mail:","petro@mail.com")
    field(ax,12,28,32,"Паспорт/ІПН:","МК123456")
    field(ax,12,22,32,"Дата народж.:","1990-05-12")
    button(ax,25,9,12,"Зберегти","#27ae60"); button(ax,38,9,10,"Відміна","#7f8c8d")
    plt.tight_layout(); plt.savefig(OUT+"ui_client.png",dpi=150,bbox_inches="tight"); plt.close()

def mock_claim():
    fig,ax=plt.subplots(figsize=(5.8,6),dpi=150); ax.set_xlim(0,58); ax.set_ylim(0,60); ax.axis("off")
    win_frame(ax,4,3,50,54,"Реєстрація страхового випадку")
    field(ax,9,47,40,"Поліс:","POL-2026.. — Авто ▾")
    field(ax,9,40,40,"Дата випадку:","2026-06-20")
    ax.text(9,36,"Опис:",fontsize=8,zorder=4)
    ax.add_patch(Rectangle((9,24),40,10,facecolor="white",edgecolor="#95a5a6",zorder=3))
    ax.text(10,32,"ДТП на перехресті, пошкоджено\nпередній бампер та фару.",fontsize=7,color="#555",va="top",zorder=4)
    field(ax,9,18,18,"Сума збитку:","45000 грн")
    field(ax,30,18,19,"Статус:","На розгляді ▾")
    button(ax,28,9,12,"Зберегти","#27ae60"); button(ax,41,9,10,"Відміна","#7f8c8d")
    plt.tight_layout(); plt.savefig(OUT+"ui_claim.png",dpi=150,bbox_inches="tight"); plt.close()

def mock_settings():
    fig,ax=plt.subplots(figsize=(5.5,6),dpi=150); ax.set_xlim(0,55); ax.set_ylim(0,62); ax.axis("off")
    win_frame(ax,4,3,47,56,"Налаштування")
    ax.add_patch(Rectangle((9,44),38,12,facecolor="#eef3f7",edgecolor="#aab",zorder=2))
    ax.text(10,54,"Тема оформлення",fontsize=8,fontweight="bold",zorder=4)
    ax.add_patch(plt.Circle((12,50),0.8,facecolor="#2980b9",edgecolor="#888",zorder=4)); ax.text(14.5,50,"Світла",fontsize=7.5,va="center",zorder=4)
    ax.add_patch(plt.Circle((12,47),0.8,facecolor="white",edgecolor="#888",zorder=4)); ax.text(14.5,47,"Темна",fontsize=7.5,va="center",zorder=4)
    ax.add_patch(Rectangle((9,28),38,13,facecolor="#eef3f7",edgecolor="#aab",zorder=2))
    ax.text(10,39,"Шрифт інтерфейсу",fontsize=8,fontweight="bold",zorder=4)
    field(ax,12,34,32,"Гарнітура:","Segoe UI ▾")
    field(ax,12,29,18,"Розмір:","10 пт")
    check(ax,11,22,"Підтверджувати видалення",on=True)
    button(ax,9,17,14,"Колір…","#2980b9"); ax.add_patch(Rectangle((25,17),6,3,facecolor="#2980b9",edgecolor="#888",zorder=4))
    button(ax,9,9,16,"Зберегти","#27ae60"); button(ax,27,9,12,"За замовч.","#7f8c8d")
    plt.tight_layout(); plt.savefig(OUT+"ui_settings.png",dpi=150,bbox_inches="tight"); plt.close()

def mock_report():
    fig,ax=plt.subplots(figsize=(6,6),dpi=150); ax.set_xlim(0,60); ax.set_ylim(0,60); ax.axis("off")
    win_frame(ax,3,3,54,54,"Звіт")
    ax.add_patch(Rectangle((7,12),46,40,facecolor="white",edgecolor="#aab",zorder=3))
    lines=["==========================================","        ЗВІТ СТРАХОВОЇ КОМПАНІЇ",
           "  Сформовано: 2026-06-25 14:30","==========================================","",
           "Кількість клієнтів: 12","Кількість полісів:  18","Страхових випадків: 4","",
           "Розподіл полісів за видами:","  • Автострахування — 7 шт.","  • Медичне — 5 шт.",
           "  • Майнове — 4 шт.","  • Життя — 2 шт.","","Сумарна премія:   312 450.00 грн"]
    for i,l in enumerate(lines):
        ax.text(8,50-i*2.3,l,fontfamily="monospace",fontsize=6.2,va="top",zorder=4)
    button(ax,30,6,15,"Зберегти у файл…","#2980b9"); button(ax,47,6,8,"Закрити","#7f8c8d")
    plt.tight_layout(); plt.savefig(OUT+"ui_report.png",dpi=150,bbox_inches="tight"); plt.close()

usecase(); mock_register(); mock_client(); mock_claim(); mock_settings(); mock_report()
print("figures2 done")
