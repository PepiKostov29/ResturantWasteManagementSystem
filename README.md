# ФИРА И БРАК В РЕСТОРАНТ - Тема 44
Конзолно приложение за управление на фира и брак в ресторант: съхраняване на продукти в склад, следене на срокове на годност, регистриране на брак с автоматично приспадане от наличностите, отчети за финансовите загуби по причини, категории и период и експорт и импорт на данните в CSV файлове.

СТРУКТУРА:
- source/ - кодът (.h и .cpp) и записаните данни (ingredients.csv и waste.csv)
- uml/ - UML клас диаграма (class_diagram.dot и class_diagram.png)

КОМПИЛИРАНЕ: g++ -std=c++17 source/*.cpp -o WasteManager.exe
.\WasteManager.exe

КЛАСОВЕ:
- Ingredient - кухненски продукт: артикулен код, име, категория, мярна единица (kg, L, pcs), налично количество, доставна цена, дата на доставка, срок на годност
- WasteRecord - протокол за брак: дата и час, причина (WasteReason), бракувано количество, цена за единица, финансова загуба, отговорен служител, артикулен код на продукта
- WasteManager - управлява всичко: склада, протоколите за брак, общата загуба, отчетите, сроковете на годност и файловете
- SystemException - собствен клас за грешки

МЕНЮ
1. Add ingredient
2. Register waste
3. Show expiring ingredients
4. Show expired ingredients
5. Show losses by reason
6. Show losses by category
7. Show losses for period
8. Save data to CSV
9. Load data from CSV
10. Show all ingredients (storage)
11. Show all waste records
12. Exit

ФАЙЛОВЕ С ДАННИ

Меню 8 записва два CSV файла, а меню 9 ги зарежда. Програмата пита за имената на файловете (ingredients.csv и waste.csv), които се търсят в папката, от която е стартирана програмата.
- ingredients.csv - складът: Article Code, Name, Stock Quantity, Unit, Purchase Price, Delivery Date, Expiration Date, Category
- waste.csv - протоколите за брак: Date and Time, Reason, Waste Quantity, Loss, Responsible Person, Ingredient Article Code, Unit Price

ФОРМАТИ И ДОПУСКАНИЯ
- Дата: YYYY-MM-DD, дата и час: YYYY-MM-DD HH:MM
- Мерни единици: kg, L, pcs
- Причини за брак: 1 - Expired, 2 - StorageDamage, 3 - KitchenError, 4 - BrokenEquipment
- Срокът на годност е дата: продуктът се счита годен до 23:59 часа на тази дата
