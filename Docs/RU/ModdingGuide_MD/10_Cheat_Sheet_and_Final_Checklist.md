# Модуль 10. Шпаргалка и финальная проверка

**Навигация:** [README](./README.md) | [01. Минимальный автомобиль](./01_Minimal_Car_QuickStart.md) | [02. Экстерьер, свет и мир](./02_Exterior_Lights_and_World.md) | [03. Салон, приборка и камеры](./03_Interior_Dashboard_Cameras_Seats.md) | [04. Зеркала и дворники](./04_Mirrors_and_Wipers.md) | [05. Звуки и FMOD](./05_Sounds_and_FMOD.md) | [06. Спецификации и настройка физики](./06_Advanced_Specs_Logic_and_Reference.md) | [07. Пользовательская логика](./07_Custom_Blueprint_Logic.md) | [08. Справочник интерфейсов](./08_Vehicle_Interfaces.md) | [09. Локализация](./09_Localization.md) | **10. Шпаргалка и финальная проверка**

---

Здесь можно сверить имена из кода, найти нужный `ControlBlock` или родительский материал. Перед публикацией мода в Steam Workshop пройдите финальный чек-лист.

[Имена в коде](#1-особые-написания-в-коде) | [ControlBlock](#2-сводная-таблица-всех-controlblock) | [Материалы](#3-справочник-родительских-материалов-modmaterials) | [Чек-лист](#4-финальный-чек-лист-перед-публикацией-в-steam-workshop)

---

## 1. Особые написания в коде

> [!WARNING]
> Следующие имена зашиты в движок именно в таком виде — пишите их **символ в символ**, не «исправляя» орфографию:
> - `ControlBlock` дворников: **`Wippers`** *(с двумя `p`)*
> - Типы звуков подвески: **`SuspentionSound_FR`**, **`SuspentionSound_FL`** *(через `t`)*
> - Слот подсветки стрелки спидометра: **`SpeedometrArrow`** *(без буквы `e`)*
> - Родительские материалы: **`MI_Mod_Emissive_Ikons`** *(через `k`)*, **`MI_Mod_Stiches`** *(без `t`)*
> - Задняя ось в Акторе и `Vehicle.ini`: **`Back`** (`SuspensionBackLeft/Right`, `WheelBackLeft/Right`), а **НЕ** `Rear`!

---

## 2. Сводная таблица всех `ControlBlock`

| Имя `ControlBlock` | Куда вешается | Свойства (`Properties`: имя, тип, значения) | Модуль |
| --- | --- | --- | :-: |
| **`Camera`** | `SceneComponent` / `CameraComponent` | `Type` (`String`: `ThirdPersonBack`, `ThirdPersonFront`, `FirstPerson`, `Windshield`, `TopDown`); опц. `ArmLength` (`Float`) | [1](./01_Minimal_Car_QuickStart.md), [3](./03_Interior_Dashboard_Cameras_Seats.md) |
| **`Ignore`** | Любой вспомогательный компонент, который нужен только в редакторе | Нет. Игра пропускает компонент при создании автомобиля. Если компонент и все его дочерние компоненты нужны только в редакторе, вместо `Ignore` можно включить **`Details → Cooking → Is Editor Only`**. | [1](./01_Minimal_Car_QuickStart.md), [3](./03_Interior_Dashboard_Cameras_Seats.md), [4](./04_Mirrors_and_Wipers.md#14-предварительный-просмотр-отражения-в-редакторе) |
| **`CarPaint`** *(опц.)* | `StaticMeshComponent` / `SkeletalMeshComponent` | опц. `Exclude` (`Bool`), `SlotNames` (`StringArray`: явный список `Material Slot Name` для покраски) | [2](./02_Exterior_Lights_and_World.md) |
| **`Light`** | `BP_ExportSpotLight` / `SpotLightComponent` | `PhysicsOutput` (`StringArray`: `LowBeamIntensity`, `HighBeamIntensity`, `StopLightIntensity` и др.) | [2](./02_Exterior_Lights_and_World.md) |
| **`LogicBox`** | `BoxCollision` | *(нет свойств)* | [2](./02_Exterior_Lights_and_World.md) |
| **`FuelTank`** | `SceneComponent` *(в нулевых трансформах родителя)* | *(нет свойств)* | [2](./02_Exterior_Lights_and_World.md) |
| **`RainBlocker`** | `StaticMeshComponent` *(с `MM_Wireframe`)* | *(нет свойств)* | [2](./02_Exterior_Lights_and_World.md) |
| **`SteeringWheel`** | `StaticMeshComponent` *(внутри `InteriorObjects`)* | *(нет свойств)* | [3](./03_Interior_Dashboard_Cameras_Seats.md) |
| **`SpeedArrow`** | `StaticMeshComponent` *(стрелка в позиции 0)* | `MaxAngle` (`Float`), `MaxValue` (`Float`) | [3](./03_Interior_Dashboard_Cameras_Seats.md) |
| **`RPMArrow`** | `StaticMeshComponent` *(стрелка в позиции 0)* | `MaxAngle` (`Float`), `MaxValue` (`Float`) | [3](./03_Interior_Dashboard_Cameras_Seats.md) |
| **`FuelArrow`** | `StaticMeshComponent` *(стрелка в позиции 0)* | `MaxAngle` (`Float`) | [3](./03_Interior_Dashboard_Cameras_Seats.md) |
| **`CoolantTemperatureArrow`** | `StaticMeshComponent` *(стрелка в позиции 0)* | `MaxAngle` (`Float`), `MinValue` (`Float`), `MaxValue` (`Float`) | [3](./03_Interior_Dashboard_Cameras_Seats.md) |
| **`SalonLights`** | `SceneComponent` *(или скопированный `DashboardController`)* | Ключ = канал физики (`*Intensity`), значение = `StringArray` имён слотов материалов | [3](./03_Interior_Dashboard_Cameras_Seats.md) |
| **`Seats`** | `StaticMeshComponent` *(с сокетами `<Имя>_Landing`)* | `Names` (`StringArray`, напр. `["Seat0"]`), опц. `DriverIndex` (`Int`, напр. `0`) | [3](./03_Interior_Dashboard_Cameras_Seats.md) |
| **`CarToy`** | `SceneComponent` *(или `SM_Cosmonaft_Anim`)* | *(нет свойств)* | [3](./03_Interior_Dashboard_Cameras_Seats.md) |
| **`Mirror`** | `StaticMeshComponent` *(с сокетом `Camera` и UV1)* | опц. `FOV` (`Float`, реком. `20–40`) | [4](./04_Mirrors_and_Wipers.md) |
| **`Wippers`** *(два `p`!)* | `SkeletalMeshComponent` *(Animation Asset)* | `Side` (`String`: `Front` или `Rear`); опц. `WiperSockets` (`StringArray`: пары `"UpperSocket:BottomSocket"`) | [4](./04_Mirrors_and_Wipers.md) |
| **`Window`** | `StaticMeshComponent` *(внутреннее стекло `Inner` с UV1, `AssetMeshBoundData` и `MI_Mod_Glass`)* | опц. `WiperSide` (`String`: `Front`, `Rear`), `DropsPixelsPerCm` (`Int`: `1..100`) | [4](./04_Mirrors_and_Wipers.md) |
| **`SoundEvent`** | `SceneComponent` | `Type` (`String`, обяз.); опц. `MinimumAttenuationDistance` / `MaximumAttenuationDistance` (`Float`); парой `Bank` (`String`) + `EventName` (`String`) | [5](./05_Sounds_and_FMOD.md) |

---

## 3. Справочник родительских материалов (`ModMaterials`)

Папка в проекте: `Content/Common/MasterMaterials/VehicleMaterials/ModMaterials/`

| Материал | Назначение |
| --- | --- |
| `MI_Mod_CarPaint` | Окрашенные части кузова (поддерживает текстуру ливреи `Livery` с альфа-маской; автоматически участвует в покраске). |
| `MI_Mod_VehicleIcon` | Окрашиваемая иконка превью автомобиля для поля `Image` в `DA_<ИмяМода>` (параметры `BaseTexture` и `VehicleMask`, **без** VT). |
| `MI_Mod_Exterior` | Пластик, хром, неокрашенные элементы кузова, диски колёс, суппорты. |
| `MI_Mod_Tyre` | Покрышки (шины) колёс. |
| `MI_Mod_Glass` | Стёкла автомобиля и плафоны фар (прозрачные и цветные). |
| `MI_Mod_Emissive_Beam` | Внешние светящиеся элементы кузова (лампы фар, поворотников, стоп-сигналов). |
| `MI_Mod_Wipers` | Щётки и поводки стеклоочистителей (дворников). |
| `MI_Mod_Vehicle_Interior` | Обшивка, торпедо, сиденья и основные поверхности салона. |
| `MI_Mod_PanelGlass` | Защитное стекло приборной панели. |
| `MI_Mod_Stiches` | Материалы салона с маской прозрачности (строчка сидений, оплётка руля). |
| `MI_Mod_Mirror` | Материал плафона / корпуса центрального салонного зеркала. |
| `MI_Mod_Emissive_Ikons` | Светящиеся иконки-индикаторы на приборной панели (дашборде). |
| `MI_Mod_Emissive_Panel` | Светящиеся элементы приборной панели (стрелки, шкалы). |
| `MI_Mod_Emissive_Saloon` | Подсвечиваемые кнопки в салоне (стеклоподъёмники, переключатели и т. п.). |
| `MI_Mod_LicensePlate` | **Не используется** в модах (слот `LicensePlates` оставляется пустым, игра подставляет материал сама). |

---

## 4. Финальный чек-лист перед публикацией в Steam Workshop

- [ ] Ассеты, конфиги и звуковые банки каждого мода лежат в отдельной папке `Plugins/Mods/Content/<ИмяМода>/`. В именах нет кириллицы и пробелов.
- [ ] Все 3D-текстуры имеют включённый `Virtual Texture Streaming` (метка `VT`), UI-текстуры превью/маски для `MI_Mod_VehicleIcon` — **без** VT, все `MRA`-карты имеют `Compression Settings = Masks (no sRGB)`, текстуры световых пятен `LFM_VehicleLightSpot` — `Alpha`.
- [ ] Не использовано ни одного кастомного `Master Material` — только `Material Instance` от `MI_Mod_*`.
- [ ] У Актора и всех компонентов `Scale = (1.0, 1.0, 1.0)`.
- [ ] Физическая коллизия `BlockAllDynamic` настроена **только** на `Body`; на всех остальных узлах (колёса, суппорты, салон, стёкла, зеркала, дворники) выставлено `NoCollision` и отключено `Receives Decals`.
- [ ] Все пути в `Vehicle.ini` и `options.xml` указывают на вашу папку (`../Plugins/Mods/Content/<ИмяМода>/...`) или общие пути `Common/...`, а перед точкой с запятой `;` нет пробелов.
- [ ] На всех зеркалах добавлен сокет `Camera`, на зеркалах и стёклах (`Window`) запущен `Generate UVs by Vertex Positions` (Nanite выключен) и ассеты сохранены; на дворниках заданы сокеты и `WiperSockets` (если нужно стирание капель).
- [ ] Все изменённые файлы в UE сохранены (`Ctrl + Shift + S`), все Blueprints скомпилированы (**Compile** без ошибок).
- [ ] После запуска `build_mod_dlc.bat` в `Saved\DLC\Windows\` появился отдельный `<ИмяМода>.pak`. Для проверки в `CityCarDriving2/Content/Paks/` и публикации выбран файл с именем папки мода.
- [ ] Автомобиль протестирован днём, ночью (свет и приборка), в дождь (`RainBlocker`, капли на стёклах `Window` и стирание дворниками), на АЗС (`FuelTank`), при выборе цвета в меню / перекраске в мастерской и во всех камерах.
- [ ] Если мод [локализован](./09_Localization.md), переводы скомпилированы через **Compile Text** перед сборкой `.pak`. Название и характеристики автомобиля проверены в игре на всех четырёх языках.
