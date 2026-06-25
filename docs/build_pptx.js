const pptxgen = require("pptxgenjs");
const P = new pptxgen();
P.layout = "LAYOUT_WIDE";          // 13.3 x 7.5
P.author = "Волощук Андрій";
P.title = "Страхова компанія — обчислювальна практика";

const DOCS = "/root/work/StrahovaCompany/docs/";
const NAVY = "16263F", NAVY2 = "1E3A5F", TEAL = "16A085", BLUE = "2980B9",
      LIGHT = "F5F8FB", GRAY = "5A6B7B", WHITE = "FFFFFF", DARKTXT = "243140",
      CARD = "FFFFFF", GREEN = "27AE60";

const W = 13.333, H = 7.5;
const TOC_SLIDE = 2, CONC_SLIDE = 17;
const shadow = () => ({ type: "outer", color: "000000", blur: 8, offset: 3, angle: 90, opacity: 0.18 });

function header(slide, title) {
  slide.addShape(P.shapes.ROUNDED_RECTANGLE, { x: 0.6, y: 0.5, w: 0.26, h: 0.26,
    fill: { color: TEAL }, rectRadius: 0.06 });
  slide.addText(title, { x: 1.0, y: 0.36, w: 11.6, h: 0.6, fontSize: 28, bold: true,
    color: NAVY2, fontFace: "Calibri", margin: 0, valign: "middle" });
}

function nav(slide, idx) {
  slide.addText(String(idx), { x: 0.5, y: 7.05, w: 1, h: 0.3, fontSize: 11, color: GRAY, fontFace: "Calibri", margin: 0 });
  const prev = Math.max(1, idx - 1), next = Math.min(18, idx + 1);
  slide.addText([
    { text: "Зміст", options: { hyperlink: { slide: TOC_SLIDE }, color: TEAL, bold: true } },
    { text: "   •   ", options: { color: "BBBBBB" } },
    { text: "Попередній", options: { hyperlink: { slide: prev }, color: GRAY } },
    { text: "   ", options: {} },
    { text: "Наступний", options: { hyperlink: { slide: next }, color: GRAY } },
    { text: "   •   ", options: { color: "BBBBBB" } },
    { text: "Висновки", options: { hyperlink: { slide: CONC_SLIDE }, color: TEAL, bold: true } },
  ], { x: 6.8, y: 7.02, w: 6.0, h: 0.35, fontSize: 12, align: "right", fontFace: "Calibri", margin: 0 });
}

function contentSlide(title, idx) {
  const s = P.addSlide();
  s.background = { color: LIGHT };
  header(s, title);
  nav(s, idx);
  return s;
}

function card(slide, x, y, w, h, fill) {
  slide.addShape(P.shapes.ROUNDED_RECTANGLE, { x, y, w, h, fill: { color: fill || CARD },
    rectRadius: 0.08, shadow: shadow() });
}

// ===================================================== 1. ТИТУЛЬНИЙ
{
  const s = P.addSlide();
  s.background = { color: NAVY };
  s.addImage({ path: DOCS + "../resources/icons/logo.png", x: 6.17, y: 0.9, w: 1.0, h: 1.0 });
  s.addText("Інформаційна система", { x: 1, y: 2.2, w: 11.33, h: 0.7, fontSize: 32,
    color: "CADCFC", align: "center", fontFace: "Calibri" });
  s.addText("«Страхова компанія»", { x: 1, y: 2.85, w: 11.33, h: 1.0, fontSize: 46, bold: true,
    color: WHITE, align: "center", fontFace: "Calibri" });
  s.addText("Звіт з обчислювальної практики", { x: 1, y: 4.05, w: 11.33, h: 0.5, fontSize: 20,
    color: "9FB3C8", align: "center", italic: true, fontFace: "Calibri" });
  s.addText([
    { text: "Виконав: студент Волощук Андрій", options: { breakLine: true } },
    { text: "Технології: C++ · Qt · SQLite", options: {} },
  ], { x: 1, y: 5.6, w: 11.33, h: 1.0, fontSize: 18, color: "CADCFC", align: "center", fontFace: "Calibri" });
  s.addText("2026", { x: 1, y: 6.7, w: 11.33, h: 0.4, fontSize: 16, color: "6E8198", align: "center" });
}

// ===================================================== 2. ЗМІСТ
{
  const s = contentSlide("Зміст", 2);
  const items = [
    ["Вступ. Актуальність і мета", 3],
    ["Завдання роботи", 4],
    ["Аналіз предметної області", 5],
    ["Засоби розробки", 6],
    ["Архітектура застосунку", 7],
    ["Діаграма класів", 8],
    ["Принципи ООП", 9],
    ["База даних", 10],
    ["Розрахунок страхових премій", 11],
    ["Інтерфейс: головне вікно", 12],
    ["Інтерфейс: оформлення полісу", 13],
    ["Функціональні можливості", 14],
    ["Демонстрація роботи (відео)", 15],
    ["Тестування", 16],
    ["Висновки", 17],
  ];
  const colX = [0.9, 7.0];
  items.forEach((it, i) => {
    const col = i < 8 ? 0 : 1;
    const row = i < 8 ? i : i - 8;
    const y = 1.5 + row * 0.66;
    const x = colX[col];
    s.addShape(P.shapes.OVAL, { x, y: y + 0.02, w: 0.42, h: 0.42, fill: { color: i % 2 ? BLUE : TEAL } });
    s.addText(String(i + 1), { x, y: y + 0.02, w: 0.42, h: 0.42, fontSize: 14, bold: true,
      color: WHITE, align: "center", valign: "middle", margin: 0 });
    s.addText(it[0], { x: x + 0.55, y: y, w: 5.2, h: 0.46, fontSize: 16, color: DARKTXT,
      valign: "middle", margin: 0, hyperlink: { slide: it[1] }, fontFace: "Calibri" });
  });
}

// ===================================================== 3. ВСТУП
{
  const s = contentSlide("Вступ. Актуальність і мета", 3);
  card(s, 0.7, 1.4, 6.6, 5.2);
  s.addText("Актуальність", { x: 1.0, y: 1.65, w: 6.0, h: 0.5, fontSize: 20, bold: true, color: TEAL, fontFace: "Calibri" });
  s.addText([
    { text: "Зростання обсягів даних про клієнтів, поліси та страхові випадки.", options: { bullet: true, breakLine: true, paraSpaceAfter: 8 } },
    { text: "Ручний облік: помилки, повільний пошук, ризик втрати даних.", options: { bullet: true, breakLine: true, paraSpaceAfter: 8 } },
    { text: "Нові вимоги до прозорості та швидкості обслуговування.", options: { bullet: true, breakLine: true, paraSpaceAfter: 8 } },
    { text: "Потреба у спеціалізованому програмному забезпеченні.", options: { bullet: true } },
  ], { x: 1.0, y: 2.2, w: 6.0, h: 4.2, fontSize: 16, color: DARKTXT, fontFace: "Calibri", valign: "top" });

  card(s, 7.6, 1.4, 5.0, 5.2, NAVY2);
  s.addText("Мета роботи", { x: 7.9, y: 1.7, w: 4.4, h: 0.5, fontSize: 20, bold: true, color: "7FE3C8", fontFace: "Calibri" });
  s.addText("Розробити настільний застосунок для автоматизації діяльності страхової компанії з використанням C++, Qt та SQLite.",
    { x: 7.9, y: 2.4, w: 4.4, h: 2.0, fontSize: 17, color: WHITE, fontFace: "Calibri", valign: "top" });
  s.addText([
    { text: "Об’єкт: ", options: { bold: true, color: "7FE3C8" } },
    { text: "процеси обліку у страховій компанії.", options: { color: "CADCFC", breakLine: true } },
    { text: "Предмет: ", options: { bold: true, color: "7FE3C8" } },
    { text: "програмні засоби автоматизації цих процесів.", options: { color: "CADCFC" } },
  ], { x: 7.9, y: 4.6, w: 4.4, h: 1.7, fontSize: 14, fontFace: "Calibri", valign: "top" });
}

// ===================================================== 4. ЗАВДАННЯ
{
  const s = contentSlide("Завдання роботи", 4);
  const tasks = [
    "Проаналізувати предметну область та бізнес-процеси",
    "Обґрунтувати вибір засобів розробки",
    "Сформулювати вимоги до застосунку",
    "Спроєктувати архітектуру та базу даних",
    "Розробити ієрархію класів за принципами ООП",
    "Реалізувати графічний інтерфейс на Qt",
    "Реалізувати авторизацію, ролі та CRUD-операції",
    "Реалізувати пошук, звіти, експорт/імпорт даних",
    "Протестувати розроблений застосунок",
  ];
  tasks.forEach((t, i) => {
    const col = i < 5 ? 0 : 1;
    const row = i < 5 ? i : i - 5;
    const x = col ? 7.0 : 0.8;
    const y = 1.55 + row * 1.02;
    card(s, x, y, 5.5, 0.86);
    s.addShape(P.shapes.OVAL, { x: x + 0.18, y: y + 0.21, w: 0.45, h: 0.45, fill: { color: BLUE } });
    s.addText(String(i + 1), { x: x + 0.18, y: y + 0.21, w: 0.45, h: 0.45, fontSize: 16, bold: true,
      color: WHITE, align: "center", valign: "middle", margin: 0 });
    s.addText(t, { x: x + 0.8, y: y, w: 4.55, h: 0.86, fontSize: 14, color: DARKTXT,
      valign: "middle", margin: 0, fontFace: "Calibri" });
  });
}

// ===================================================== 5. ПРЕДМЕТНА ОБЛАСТЬ
{
  const s = contentSlide("Аналіз предметної області", 5);
  card(s, 0.7, 1.4, 7.4, 5.4);
  s.addImage({ path: DOCS + "usecase.png", x: 0.9, y: 1.6, sizing: { type: "contain", w: 7.0, h: 5.0 } });
  card(s, 8.4, 1.4, 4.2, 5.4, NAVY2);
  s.addText("Ролі користувачів", { x: 8.7, y: 1.7, w: 3.6, h: 0.5, fontSize: 19, bold: true, color: "7FE3C8", fontFace: "Calibri" });
  s.addText([
    { text: "Адміністратор", options: { bold: true, color: WHITE, breakLine: true } },
    { text: "повний доступ, керування користувачами", options: { color: "CADCFC", breakLine: true, paraSpaceAfter: 12, fontSize: 13 } },
    { text: "Страховий агент", options: { bold: true, color: WHITE, breakLine: true } },
    { text: "клієнти, поліси, випадки, звіти", options: { color: "CADCFC", breakLine: true, paraSpaceAfter: 12, fontSize: 13 } },
    { text: "Користувач", options: { bold: true, color: WHITE, breakLine: true } },
    { text: "перегляд даних і пошук", options: { color: "CADCFC", fontSize: 13 } },
  ], { x: 8.7, y: 2.4, w: 3.6, h: 4.0, fontSize: 15, fontFace: "Calibri", valign: "top" });
}

// ===================================================== 6. ЗАСОБИ
{
  const s = contentSlide("Засоби розробки", 6);
  const tools = [
    ["C++", "Продуктивна мова з повною підтримкою об’єктно-орієнтованого програмування", BLUE],
    ["Qt", "Кросплатформний фреймворк: віджети, сигнали і слоти, робота з БД", TEAL],
    ["SQLite", "Вбудована реляційна СУБД — без сервера, вся база в одному файлі", "8E44AD"],
  ];
  tools.forEach((t, i) => {
    const x = 0.8 + i * 4.15;
    card(s, x, 1.7, 3.8, 4.6);
    s.addShape(P.shapes.OVAL, { x: x + 1.4, y: 2.0, w: 1.0, h: 1.0, fill: { color: t[2] } });
    s.addText(t[0], { x: x + 1.4, y: 2.0, w: 1.0, h: 1.0, fontSize: 19, bold: true, color: WHITE,
      align: "center", valign: "middle", margin: 0 });
    s.addText(t[1], { x: x + 0.3, y: 3.3, w: 3.2, h: 2.6, fontSize: 16, color: DARKTXT,
      align: "center", fontFace: "Calibri", valign: "top" });
  });
}

// ===================================================== 7. АРХІТЕКТУРА
{
  const s = contentSlide("Архітектура застосунку", 7);
  card(s, 2.4, 1.35, 8.5, 5.5);
  s.addImage({ path: DOCS + "architecture.png", x: 2.7, y: 1.55, sizing: { type: "contain", w: 7.9, h: 5.1 } });
}

// ===================================================== 8. UML
{
  const s = contentSlide("Діаграма класів (UML)", 8);
  card(s, 0.7, 1.35, 11.9, 5.5);
  s.addImage({ path: DOCS + "uml_classes.png", x: 1.0, y: 1.5, sizing: { type: "contain", w: 11.3, h: 5.2 } });
}

// ===================================================== 9. ООП
{
  const s = contentSlide("Принципи ООП у проєкті", 9);
  const pr = [
    ["Інкапсуляція", "Закриті поля класів, доступ через гетери та сетери", TEAL],
    ["Наслідування", "Person → Client, Employee → Agent, Administrator", BLUE],
    ["Поліморфізм", "Віртуальний метод calculatePremium() для кожного виду", "8E44AD"],
    ["Абстракція", "Абстрактні класи Person та InsurancePolicy", "E67E22"],
  ];
  pr.forEach((p, i) => {
    const x = 0.8 + (i % 2) * 6.15;
    const y = 1.6 + Math.floor(i / 2) * 2.55;
    card(s, x, y, 5.8, 2.3);
    s.addShape(P.shapes.ROUNDED_RECTANGLE, { x: x + 0.3, y: y + 0.35, w: 0.5, h: 0.5, fill: { color: p[2] }, rectRadius: 0.1 });
    s.addText(p[0], { x: x + 1.0, y: y + 0.3, w: 4.6, h: 0.6, fontSize: 19, bold: true, color: NAVY2,
      valign: "middle", margin: 0, fontFace: "Calibri" });
    s.addText(p[1], { x: x + 0.35, y: y + 1.05, w: 5.1, h: 1.1, fontSize: 15, color: DARKTXT, fontFace: "Calibri", valign: "top" });
  });
}

// ===================================================== 10. БАЗА ДАНИХ
{
  const s = contentSlide("База даних (SQLite)", 10);
  card(s, 1.4, 1.35, 10.5, 5.5);
  s.addImage({ path: DOCS + "db_schema.png", x: 1.7, y: 1.55, sizing: { type: "contain", w: 9.9, h: 5.1 } });
}

// ===================================================== 11. ПРЕМІЇ
{
  const s = contentSlide("Розрахунок страхових премій", 11);
  s.addText("Кожен вид страхування реалізує власний метод розрахунку премії (поліморфізм):",
    { x: 0.8, y: 1.4, w: 11.7, h: 0.5, fontSize: 16, color: DARKTXT, fontFace: "Calibri", italic: true });
  const head = (t) => ({ text: t, options: { fill: { color: NAVY2 }, color: WHITE, bold: true, align: "center", valign: "middle" } });
  const rows = [
    [head("Вид страхування"), head("Базовий тариф"), head("Коефіцієнти ризику")],
    ["Авто (КАСКО)", "5%", "+ за вік авто понад 5 років"],
    ["Авто (ОСЦПВ)", "2%", "—"],
    ["Медичне", "4%", "+ вік > 40 р., + хронічні хвороби (×1,3)"],
    ["Майнове", "1,5%", "+ комерційне (×1,4), площа > 100 м²"],
    ["Страхування життя", "3%", "+ вік > 35 р., + куріння (×1,25)"],
  ];
  s.addTable(rows, { x: 0.8, y: 2.1, w: 11.7, colW: [3.4, 2.3, 6.0], rowH: 0.62,
    fontSize: 15, fontFace: "Calibri", color: DARKTXT, valign: "middle", align: "left",
    border: { pt: 1, color: "D5DEE7" }, fill: { color: WHITE } });
  s.addText("Приклад: КАСКО, авто 2018 р., страхова сума 500 000 грн  →  премія = 26 500 грн",
    { x: 0.8, y: 6.2, w: 11.7, h: 0.5, fontSize: 16, bold: true, color: GREEN, fontFace: "Calibri" });
}

// ===================================================== 12. ГОЛОВНЕ ВІКНО
{
  const s = contentSlide("Інтерфейс: головне вікно", 12);
  card(s, 1.0, 1.35, 11.3, 5.5);
  s.addImage({ path: DOCS + "ui_main.png", x: 1.3, y: 1.55, sizing: { type: "contain", w: 10.7, h: 5.1 } });
}

// ===================================================== 13. ПОЛІС
{
  const s = contentSlide("Інтерфейс: оформлення полісу", 13);
  card(s, 0.7, 1.4, 5.2, 5.4);
  s.addImage({ path: DOCS + "ui_policy.png", x: 0.95, y: 1.6, sizing: { type: "contain", w: 4.7, h: 5.0 } });
  card(s, 6.3, 1.4, 6.3, 5.4, NAVY2);
  s.addText("Особливості", { x: 6.6, y: 1.7, w: 5.7, h: 0.5, fontSize: 20, bold: true, color: "7FE3C8", fontFace: "Calibri" });
  s.addText([
    { text: "Динамічний набір полів залежно від виду страхування (QStackedWidget).", options: { bullet: true, color: WHITE, breakLine: true, paraSpaceAfter: 12 } },
    { text: "Живий перерахунок премії під час зміни параметрів.", options: { bullet: true, color: WHITE, breakLine: true, paraSpaceAfter: 12 } },
    { text: "Створюється відповідний підклас InsurancePolicy — поліморфний виклик calculatePremium().", options: { bullet: true, color: WHITE, breakLine: true, paraSpaceAfter: 12 } },
    { text: "Валідація дат і страхової суми.", options: { bullet: true, color: WHITE } },
  ], { x: 6.6, y: 2.4, w: 5.7, h: 4.2, fontSize: 16, fontFace: "Calibri", valign: "top" });
}

// ===================================================== 14. ФУНКЦІОНАЛ
{
  const s = contentSlide("Функціональні можливості", 14);
  const fns = [
    ["Авторизація та ролі", "розмежування прав доступу", TEAL],
    ["CRUD-операції", "клієнти, поліси, випадки", BLUE],
    ["Живий пошук", "миттєва фільтрація таблиць", "8E44AD"],
    ["Звітність", "зведені звіти, збереження у файл", "E67E22"],
    ["Експорт / імпорт", "обмін даними у форматі CSV", "16A085"],
    ["Налаштування", "тема й шрифт (QSettings)", "C0392B"],
  ];
  fns.forEach((f, i) => {
    const x = 0.8 + (i % 3) * 4.15;
    const y = 1.7 + Math.floor(i / 3) * 2.4;
    card(s, x, y, 3.8, 2.1);
    s.addShape(P.shapes.OVAL, { x: x + 0.3, y: y + 0.35, w: 0.6, h: 0.6, fill: { color: f[2] } });
    s.addText(f[0], { x: x + 1.05, y: y + 0.32, w: 2.6, h: 0.7, fontSize: 16, bold: true, color: NAVY2,
      valign: "middle", margin: 0, fontFace: "Calibri" });
    s.addText(f[1], { x: x + 0.32, y: y + 1.15, w: 3.2, h: 0.8, fontSize: 14, color: DARKTXT, fontFace: "Calibri", valign: "top" });
  });
}

// ===================================================== 15. ВІДЕО
{
  const s = contentSlide("Демонстрація роботи застосунку", 15);
  card(s, 2.0, 1.5, 9.3, 5.0, "0E1A2B");
  s.addShape(P.shapes.OVAL, { x: 6.16, y: 3.1, w: 1.0, h: 1.0, fill: { color: TEAL } });
  s.addText("▶", { x: 6.27, y: 3.1, w: 1.0, h: 1.0, fontSize: 32, color: WHITE, align: "center", valign: "middle", margin: 0 });
  s.addText("Відеозапис роботи застосунку", { x: 2.3, y: 4.4, w: 8.7, h: 0.5, fontSize: 22, bold: true,
    color: WHITE, align: "center", fontFace: "Calibri" });
  s.addText("Вставте сюди екранний відеозапис демонстрації функціоналу (Вставлення → Відео).",
    { x: 2.3, y: 5.0, w: 8.7, h: 0.6, fontSize: 14, color: "9FB3C8", align: "center", italic: true, fontFace: "Calibri" });
}

// ===================================================== 16. ТЕСТУВАННЯ
{
  const s = contentSlide("Тестування застосунку", 16);
  const stats = [["8", "форм інтерфейсу"], ["4", "види страхування"], ["7 / 7", "тестів пройдено"]];
  stats.forEach((st, i) => {
    const x = 0.9 + i * 4.05;
    card(s, x, 1.6, 3.7, 2.2);
    s.addText(st[0], { x: x, y: 1.8, w: 3.7, h: 1.1, fontSize: 48, bold: true, color: TEAL, align: "center", fontFace: "Calibri" });
    s.addText(st[1], { x: x, y: 3.0, w: 3.7, h: 0.6, fontSize: 16, color: DARKTXT, align: "center", fontFace: "Calibri" });
  });
  card(s, 0.9, 4.1, 11.5, 2.6);
  s.addText("Функціональне тестування (чорна скринька)", { x: 1.2, y: 4.3, w: 11, h: 0.5, fontSize: 18, bold: true, color: NAVY2, fontFace: "Calibri" });
  s.addText([
    { text: "Авторизація з правильними та хибними даними — коректно.", options: { bullet: true, breakLine: true, paraSpaceAfter: 6 } },
    { text: "CRUD-операції над клієнтами, полісами, випадками — коректно.", options: { bullet: true, breakLine: true, paraSpaceAfter: 6 } },
    { text: "Розрахунок премій усіх видів — збігається з очікуваним.", options: { bullet: true, breakLine: true, paraSpaceAfter: 6 } },
    { text: "Розмежування прав за ролями — працює.", options: { bullet: true } },
  ], { x: 1.2, y: 4.85, w: 11, h: 1.7, fontSize: 15, color: DARKTXT, fontFace: "Calibri", valign: "top" });
}

// ===================================================== 17. ВИСНОВКИ
{
  const s = P.addSlide();
  s.background = { color: NAVY };
  s.addShape(P.shapes.ROUNDED_RECTANGLE, { x: 0.6, y: 0.5, w: 0.26, h: 0.26, fill: { color: TEAL }, rectRadius: 0.06 });
  s.addText("Висновки", { x: 1.0, y: 0.36, w: 11.6, h: 0.6, fontSize: 28, bold: true, color: WHITE, fontFace: "Calibri", margin: 0, valign: "middle" });
  s.addText("17", { x: 0.5, y: 7.05, w: 1, h: 0.3, fontSize: 11, color: "6E8198", margin: 0 });
  s.addText([
    { text: "Розроблено настільний застосунок для автоматизації страхової компанії на C++, Qt і SQLite.", options: { bullet: true, breakLine: true, paraSpaceAfter: 14 } },
    { text: "Застосовано всі принципи ООП: інкапсуляцію, наслідування, поліморфізм та абстракцію.", options: { bullet: true, breakLine: true, paraSpaceAfter: 14 } },
    { text: "Реалізовано авторизацію з ролями, CRUD, розрахунок премій, пошук, звітність та експорт/імпорт.", options: { bullet: true, breakLine: true, paraSpaceAfter: 14 } },
    { text: "Усі вимоги виконано; тестування підтвердило працездатність застосунку.", options: { bullet: true, breakLine: true, paraSpaceAfter: 14 } },
    { text: "Перспективи: нові види страхування, інтеграція з онлайн-сервісами, розширена аналітика.", options: { bullet: true } },
  ], { x: 1.2, y: 1.6, w: 11.0, h: 5.0, fontSize: 19, color: "E6EEF7", fontFace: "Calibri", valign: "top" });
}

// ===================================================== 18. ДЯКУЮ
{
  const s = P.addSlide();
  s.background = { color: NAVY };
  s.addImage({ path: DOCS + "../resources/icons/logo.png", x: 6.17, y: 1.7, w: 1.0, h: 1.0 });
  s.addText("Дякую за увагу!", { x: 1, y: 3.0, w: 11.33, h: 1.0, fontSize: 44, bold: true, color: WHITE, align: "center", fontFace: "Calibri" });
  s.addText("Готовий відповісти на запитання", { x: 1, y: 4.1, w: 11.33, h: 0.6, fontSize: 20, color: "9FB3C8", align: "center", italic: true, fontFace: "Calibri" });
  s.addText("Вихідний код проєкту доступний у Git-репозиторії", { x: 1, y: 5.3, w: 11.33, h: 0.5, fontSize: 15, color: "6E8198", align: "center", fontFace: "Calibri" });
}

P.writeFile({ fileName: DOCS + "Презентація_Страхова_компанія.pptx" }).then(f => console.log("PPTX OK"));
