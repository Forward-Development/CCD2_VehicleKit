# Модуль 6. Спецификации и настройка физики

**Навигация:** [README](./README.md) | [01. Минимальный автомобиль](./01_Minimal_Car_QuickStart.md) | [02. Экстерьер, свет и мир](./02_Exterior_Lights_and_World.md) | [03. Салон, приборка и камеры](./03_Interior_Dashboard_Cameras_Seats.md) | [04. Зеркала и дворники](./04_Mirrors_and_Wipers.md) | [05. Звуки и FMOD](./05_Sounds_and_FMOD.md) | **06. Спецификации и настройка физики** | [07. Пользовательская логика](./07_Custom_Blueprint_Logic.md) | [08. Справочник интерфейсов](./08_Vehicle_Interfaces.md) | [09. Локализация](./09_Localization.md) | [10. Шпаргалка и финальная проверка](./10_Cheat_Sheet_and_Final_Checklist.md)

---

В этом модуле вы добавите характеристики на карточку автомобиля, настроите переключаемые комплектации и узнаете, как изменить параметры физической модели в `VehicleLib`.

---

## 1. Расширенные спецификации в `DA_<ИмяМода>` (`PDA_PrototypedVehicleSpecification`)

Базовые поля (`Name`, `Image`, `Class`, `EngineTypes`, `TransmissionTypes`, `ColorPresets`) вы уже настроили в [Модуле 1](./01_Minimal_Car_QuickStart.md#шаг-6-создание-паспорта-автомобиля-pda_prototypedvehiclespecification). Помимо них в секции **Custom** доступны два мощных инструмента:

### 1.1. Косметические характеристики на карточке (`CustomSpecifications`)
Позволяют вывести любые справочные параметры автомобиля (привод, максимальная скорость, грузоподъёмность, мощность и т. д.) прямо на карточку выбора транспорта в меню.
- На карточке автомобиля сейчас отображаются **первые 5 параметров** из списка `CustomSpecifications`.
- У каждого элемента заполняются поля `Name` (название характеристики) и `Value` (значение).

![Настройка списка CustomSpecifications в Data Asset](./images/m6_custom_specs_ue.png)

![Отображение CustomSpecifications на карточке автомобиля в меню игры](./images/m6_custom_specs_card.png)

### 1.2. Функциональные переключаемые комплектации (`MultiSpecifications`)
Работают точно так же, как выбор типа КПП (`TransmissionTypes`), и позволяют игроку **прямо в меню настроек автомобиля** переключать любые ваши физические опции — например, тип шин (летние/зимние/спорт), разные двигатели, подвески или пакеты настроек!

Как связать `MultiSpecifications` с физикой:
1. В **`DA_<ИмяМода>` → `MultiSpecifications`** добавьте новую спецификацию (например, `Name = "Tire Type"`), внутри её массива `Values` добавьте варианты (например, `Summer`, `Sport`), включите на каждом **`Bound to Option`** и укажите **`Option Name`** и **`Option Value`**.
2. В файле **`options.xml`** в папке мода объявите опцию с точно такими же именами (с `SetSchema="false"`, так как `SetSchema="true"` может быть только у одной опции — обычно у `TransmissionType`):
```xml
<Option Name="TireType" SetSchema="false">
    <OptionValue Value="Summer" />
    <OptionValue Value="Sport" />
</Option>
```
3. В файле **`Vehicle.ini`** добавьте секции переопределения параметров вида `[ИмяКомпонента.ИмяОпции.ЗначениеОпции]`:
```ini
[WheelFrontLeft.TireType.Sport]
FrictionCoeff = 1.15
```
4. Все связанные с опциями `MultiSpecifications` **автоматически появятся** в меню настроек выбранного автомобиля в игре!

![Настройка MultiSpecifications с привязкой к опциям](./images/m6_multi_specs_ue.png)

![Отображение MultiSpecifications в игровом меню настроек автомобиля](./images/m6_multi_specs_menu.png)

---

## 2. Переход к глубокой настройке физики (`VehicleLib`)

Все стандартные XML-схемы и таблицы кривых лежат в основном проекте по путям:
- Схемы: **`Content/Common/Vehicles/MotorCars/Schemes/`** (`AwdAuto.xml`, `AwdManual.xml`, `FwdAuto.xml`, `FwdManual.xml`, `RwdAuto.xml`, `RwdManual.xml`)
- Таблицы кривых: **`Content/Common/Vehicles/MotorCars/Tables/`** (`SpringProgression.csv`, `EngineVibration.csv`, `WheelForceLat.csv`, `WheelForceLon.csv` и др.)

> [!IMPORTANT]
> **Правило редактирования схем и таблиц:**
> Никогда не изменяйте файлы внутри `Content/Common/Vehicles/MotorCars/` — они не попадут в ваш `.pak`!
> Если вы хотите изменить схему или кривую под свой автомобиль — **скопируйте файл в папку вашего мода** `Plugins/Mods/Content/<ИмяМода>/` и пропишите к нему относительный путь `../Plugins/Mods/Content/<ИмяМода>/<Файл>` в `Vehicle.ini` / `options.xml`.

Подробный справочник по всем 46 классам компонентов физики, формулам расчёта и каналам ввода/вывода находится в отдельном руководстве **`VehicleLib_HTML`**:
- **[README (VehicleLib)](../VehicleLib_MD/README.md)** — архитектура файлов и единицы измерения
- **[00. Быстрый старт физики](../VehicleLib_MD/00_Quick_Start.md)** — формулы расчёта массы, ЦТ, подвески, `Engine.csv`, АКПП/МКПП и 5 контрольных тестов
- **[01. Архитектура и конфиги](../VehicleLib_MD/01_Architecture_and_Config.md)** — создание своих XML-схем (например, `EngineDiesel + Turbocharger`), форматы `.csv`
- **[02. Именованный ввод/вывод](../VehicleLib_MD/02_Named_IO_and_States.md)** — все каналы `*Intensity`, входы и состояния
- **[03. Трансмиссия](../VehicleLib_MD/03_Components_TorqueTrain.md)** — ДВС, стартер, сцепление, ГДТ, КПП, дифференциалы, тормоза, шины
- **[04. Электрика](../VehicleLib_MD/04_Components_Electrics.md)** — цепи, АКБ, `CarElectrics`
- **[05. Шасси и подсистемы](../VehicleLib_MD/05_Components_Chassis_and_Subsystems.md)** — подвеска, рулевое, турбонаддув, аэродинамика, ABS/TCS

---

В **[Модуле 7. Пользовательская логика](./07_Custom_Blueprint_Logic.md)** вы узнаете, как получить доступ к физике из Blueprint и анимировать ключ зажигания.
