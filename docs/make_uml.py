# Генерація UML-діаграми класів застосунку "Страхова компанія"
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.patches import FancyArrowPatch, Rectangle
plt.rcParams["font.family"] = "DejaVu Sans"

fig, ax = plt.subplots(figsize=(16, 11), dpi=150)
ax.set_xlim(0, 100)
ax.set_ylim(0, 100)
ax.axis("off")

HDR = "#2980b9"
ABS = "#8e44ad"
FILL = "#eef5fb"
EDGE = "#1f5c8a"

def uml(x, y, w, name, attrs, methods, abstract=False, hcolor=HDR):
    lh = 2.0
    n_at = len(attrs); n_me = len(methods)
    h_hdr = 4.2
    h_at = max(lh, n_at*lh + 1.2)
    h_me = max(lh, n_me*lh + 1.2)
    H = h_hdr + h_at + h_me
    top = y
    # header
    ax.add_patch(Rectangle((x, top-h_hdr), w, h_hdr, facecolor=hcolor, edgecolor=EDGE, lw=1.5, zorder=3))
    label = name + ("\n«abstract»" if abstract else "")
    ax.text(x+w/2, top-h_hdr/2, label, ha="center", va="center", color="white",
            fontsize=11, fontweight="bold", zorder=4, style=("italic" if abstract else "normal"))
    # attrs
    ax.add_patch(Rectangle((x, top-h_hdr-h_at), w, h_at, facecolor=FILL, edgecolor=EDGE, lw=1.5, zorder=3))
    for i, a in enumerate(attrs):
        ax.text(x+1.2, top-h_hdr-2.0-i*lh, a, ha="left", va="center", fontsize=8.3, zorder=4)
    # methods
    ax.add_patch(Rectangle((x, top-h_hdr-h_at-h_me), w, h_me, facecolor="white", edgecolor=EDGE, lw=1.5, zorder=3))
    for i, m in enumerate(methods):
        ax.text(x+1.2, top-h_hdr-h_at-2.0-i*lh, m, ha="left", va="center", fontsize=8.3, zorder=4)
    return (x, top, w, H)  # bottom = top-H

def arrow_inherit(child_box, parent_box):
    # порожній трикутник від нащадка до батька (наслідування)
    cx = child_box[0]+child_box[2]/2
    cy = child_box[1]            # top of child
    px = parent_box[0]+parent_box[2]/2
    py = parent_box[1]-parent_box[4] if len(parent_box) > 4 else parent_box[1]
    arr = FancyArrowPatch((cx, cy), (px, py-0.0),
                          arrowstyle="-|>", mutation_scale=22, lw=1.6,
                          color="#333", shrinkA=2, shrinkB=2, zorder=2)
    ax.add_patch(arr)

# ----- Ієрархія Person (ліворуч) -----
person = uml(6, 96, 26, "Person",
    ["# m_id : int", "# m_fullName : QString", "# m_phone : QString", "# m_email : QString"],
    ["+ role() : QString {pure}", "+ description() : QString", "+ гетери/сетери", "friend operator<<()"],
    abstract=True, hcolor=ABS)
person_bottom = (person[0], person[1]-person[3], person[2])

client = uml(1, 70, 22, "Client",
    ["- m_passport : QString", "- m_address : QString", "- m_birthDate : QDate"],
    ["+ role() : QString", "+ age() : int"])
employee = uml(26, 70, 22, "Employee",
    ["# m_position : QString", "# m_salary : double"],
    ["+ role() : QString"])

agent = uml(20.5, 44, 22, "Agent",
    ["- m_commissionRate : double"],
    ["+ role() : QString", "+ commissionFor() : double"])
admin = uml(45, 44, 21, "Administrator",
    ["(успадковує поля)"],
    ["+ role() : QString", "+ hasFullAccess() : bool"])

# ----- Ієрархія InsurancePolicy (праворуч) -----
policy = uml(64, 96, 32, "InsurancePolicy",
    ["# m_id : int", "# m_policyNumber : QString", "# m_clientId : int",
     "# m_startDate, m_endDate : QDate", "# m_insuredSum : double"],
    ["+ calculatePremium() {pure}", "+ insuranceType() {pure}", "+ isActive() : bool",
     "friend formatPolicy()"],
    abstract=True, hcolor=ABS)

autop = uml(58, 60, 20, "AutoPolicy",
    ["- m_carBrand : QString", "- m_carYear : int", "- m_kasko : bool"],
    ["+ calculatePremium()", "+ insuranceType()"])
healthp = uml(79.5, 60, 20, "HealthPolicy",
    ["- m_clientAge : int", "- m_hasChronic : bool"],
    ["+ calculatePremium()", "+ insuranceType()"])
propp = uml(58, 36, 20, "PropertyPolicy",
    ["- m_propertyType : QString", "- m_area : double"],
    ["+ calculatePremium()", "+ insuranceType()"])
lifep = uml(79.5, 36, 20, "LifePolicy",
    ["- m_clientAge : int", "- m_smoker : bool"],
    ["+ calculatePremium()", "+ insuranceType()"])

# ----- DatabaseManager -----
dbm = uml(28, 24, 34, "DatabaseManager «singleton»",
    ["- m_db : QSqlDatabase", "- m_lastError : QString"],
    ["+ instance() : DatabaseManager&", "+ authenticate() / registerUser()",
     "+ addClient/Policy/Claim() ...", "signal: databaseChanged()"],
    hcolor="#16a085")

def top_mid(b): return (b[0]+b[2]/2, b[1])
def bot_mid(b): return (b[0]+b[2]/2, b[1]-b[3])

def inherit(child, parent):
    cx, cy = top_mid(child)
    px, py = bot_mid(parent)
    ax.add_patch(FancyArrowPatch((cx, cy), (px, py), arrowstyle="-|>",
                 mutation_scale=24, lw=1.7, color="#333",
                 connectionstyle="arc3,rad=0.0", shrinkA=1, shrinkB=1, zorder=1))

inherit(client, person)
inherit(employee, person)
inherit(agent, employee)
inherit(admin, employee)
inherit(autop, policy)
inherit(healthp, policy)
inherit(propp, policy)
inherit(lifep, policy)

# Асоціація DatabaseManager - зберігає обʼєкти (пунктир)
ax.add_patch(FancyArrowPatch((45, 24-0), (45, 24), arrowstyle="-", color="none"))

ax.text(50, 99, "Діаграма класів застосунку «Страхова компанія»",
        ha="center", va="center", fontsize=15, fontweight="bold")
ax.text(50, 2, "Суцільна стрілка з порожнім трикутником — наслідування (узагальнення).  "
        "Абстрактні класи виділено фіолетовим.", ha="center", va="center",
        fontsize=9, color="#555")

plt.tight_layout()
plt.savefig("/root/work/StrahovaCompany/docs/uml_classes.png", dpi=150, bbox_inches="tight")
print("UML saved")
