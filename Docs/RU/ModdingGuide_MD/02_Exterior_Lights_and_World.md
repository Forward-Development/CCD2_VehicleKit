# Модуль 2. Экстерьер, оптика, подвеска и взаимодействие с миром

**Навигация:** [README](./README.md) | [01. Минимальный автомобиль](./01_Minimal_Car_QuickStart.md) | **02. Экстерьер, свет и мир** | [03. Салон, приборка и камеры](./03_Interior_Dashboard_Cameras_Seats.md) | [04. Зеркала и дворники](./04_Mirrors_and_Wipers.md) | [05. Звуки и FMOD](./05_Sounds_and_FMOD.md) | [06. Спецификации и настройка физики](./06_Advanced_Specs_Logic_and_Reference.md) | [07. Пользовательская логика](./07_Custom_Blueprint_Logic.md) | [08. Справочник интерфейсов](./08_Vehicle_Interfaces.md) | [09. Локализация](./09_Localization.md) | [10. Шпаргалка и финальная проверка](./10_Cheat_Sheet_and_Final_Checklist.md)

---

После прохождения [Модуля 1](./01_Minimal_Car_QuickStart.md) ваш автомобиль уже ездит. В этом модуле мы доведём до ума внешний вид и взаимодействие с игровым миром:
- настроим все PBR-материалы экстерьера и стёкол;
- добавим неподвижные элементы подвески (тормозные суппорты `Suspension*`);
- подключим светящиеся фары/фонари и реальные источники света, освещающие дорогу;
- настроим автомобильные номера;
- добавим зону взаимодействия с объектами мира (`LogicBox`), топливный бак (`FuelTank`) и защиту салона от капель дождя (`RainBlocker`).

---

## 1. Текстуры и материалы экстерьера

Все материалы в модах — это **PBR-материалы** (`Material Instance`), унаследованные от подготовленных родительских материалов из папки `Content/Common/MasterMaterials/VehicleMaterials/ModMaterials/` и работающие по **0-му UV-каналу**.

### 1.1. Типы PBR-текстур

| Карта | Назначение | Обязательные настройки в UE |
| --- | --- | --- |
| **Diffuse (Albedo)** | Базовый цвет поверхности (RGB). | `Virtual Texture Streaming = True` |
| **Normal** | Карта нормалей (рельеф поверхности). | `Virtual Texture Streaming = True` |
| **MRA** | Комбинированная маска по каналам:<br>• **R** — Metallic (металличность)<br>• **G** — Roughness (шероховатость)<br>• **B** — Ambient Occlusion (затенение) | `Virtual Texture Streaming = True`<br>**`Compression Settings = Masks (no sRGB)`** |
| **Emissive** | RGB-карта цвета свечения для ламп и фар. | `Virtual Texture Streaming = True` |
| **Livery** | RGB-карта ливреи/наклеек кузова; в **альфа-канале** хранится маска отделения ливреи от базовой краски. | `Virtual Texture Streaming = True` |

> [!TIP]
> Чтобы увидеть все доступные параметры `Material Instance`, откройте его двойным кликом в Content Browser и поставьте галочку слева от нужного параметра в панели **Details** — тогда значение станет активным для редактирования. Рекомендуется также изучать готовые примеры материалов в `Plugins/Mods Content/CieBensVGruppe/Materials/`.

### 1.2. Родительские материалы экстерьера

#### Окрашенная часть кузова — `MI_Mod_CarPaint`
Позволяет настраивать базовую краску автомобиля, её блеск/металлик, а также подключать текстуру ливреи (`Livery`) с маской в альфа-канале.

![Параметры Material Instance от MI_Mod_CarPaint](./images/m2_mat_carpaint.png)

> [!NOTE]
> **Автоматическая перекраска в игре и `ControlBlock` `CarPaint`:**
> В игре все слоты материалов, созданные от **`MI_Mod_CarPaint`** на любых `StaticMeshComponent` и `SkeletalMeshComponent` вашего Актора, **автоматически регистрируются в системе покраски** (работает и выбор цвета из `Color Presets` в меню, и перекраска в мастерской).
>
> Если нужно переопределить это поведение для конкретного меша, добавьте на компонент опциональный **`ControlBlock`** с именем **`CarPaint`** (`Asset User Data → Control Asset Data → Control Blocks`):
> - **`Exclude`** (`Control Property Bool`): при `True` компонент полностью исключается из покраски.
> - **`SlotNames`** (`Control Property String Array`): явный список имён слотов (`Material Slot Name`) на этом меше, которые должны краситься (вместо автопоиска по `MI_Mod_CarPaint`).

#### Пластик, хром, диски и неокрашенные детали — `MI_Mod_Exterior`
Используется для любых деталей экстерьера, на которые **не** должна наноситься базовая краска автомобиля (молдинги, решётка радиатора, хромированные элементы, днище, диски колёс, суппорты).

![Параметры Material Instance от MI_Mod_Exterior](./images/m2_mat_exterior.png)

#### Шины — `MI_Mod_Tyre`
Специализированный материал для резиновых покрышек колёс.

#### Стёкла кузова и плафоны фар — `MI_Mod_Glass`
Используется для прозрачных и цветных стёкол фар (плафонов), а также для лобового, боковых и заднего стёкол автомобиля.

![Параметры Material Instance от MI_Mod_Glass](./images/m2_mat_glass.png)

> [!NOTE]
> **Про стёкла (`Inner` / `Outer`) и капли дождя на стекле:**
> В игре `MI_Mod_Glass` поддерживает симуляцию капель дождя и стирания дворниками. Чтобы включить капли на стёклах, разделяйте стёкла на наружные и внутренние меши (`*_Outter` и `*_Inner`, как в `CieBensVGruppe/Meshes/`), и настройте внутренние `*_Inner`-стёкла по инструкции в **[Модуле 4 (раздел 3. Стёкла с каплями дождя)](./04_Mirrors_and_Wipers.md#3-стёкла-с-каплями-дождя-window)**.

---

## 2. Неподвижные части колеса / суппорты (`Suspension*`)

Если на вашем автомобиле видны тормозные суппорты или поворотные кулаки, которые должны двигаться вверх-вниз на кочках и поворачиваться вместе с передними колёсами, но **не вращаться вокруг оси колеса**, используйте узлы `Suspension*`.

### 2.1. Подготовка и импорт модели суппорта
![Пивот и ориентация 3D-модели суппорта](./images/m2_suspension_3d_pivot.png)

1. В 3D-редакторе поставьте **пивот** модели строго в центре относительно точки крепления колеса (совпадает с центром колеса). Ось вращения колеса — **`Y`**.
2. Импортируйте в UE так же, как колесо: **`Import Collisions` = выключено**, **`Fallback Collision Type` = выключено (`None`)**, **`Import Materials` = выключено**, **`Build Nanite` = выключено**.
3. Назначьте материал от родительского **`MI_Mod_Exterior`**.

### 2.2. Подключение в Акторе `V_<ИмяМода>`
1. Добавьте к **`Body`** *(рекомендуемое крепление для порядка в иерархии)* 4 компонента `StaticMeshComponent` со строгими именами из XML-схемы:
   - `SuspensionFrontLeft`
   - `SuspensionFrontRight`
   - `SuspensionBackLeft`
   - `SuspensionBackRight`
2. Выставьте всем четырём **`Collision Presets = NoCollision`** и снимите **`Receives Decals`**.
3. Перенесите координаты `Location` (в сантиметрах, положение максимально прожатой подвески, совпадающее с `Mount` в `Vehicle.ini` с инверсией `Y`) с узлов колёс на соответствующие узлы `Suspension*`.
4. Перетащите каждый узел колеса (`WheelFrontLeft`, `WheelFrontRight`, `WheelBackLeft`, `WheelBackRight`) мышкой внутрь соответствующего `Suspension*` и обнулите у колёс `Location = (0, 0, 0)`.

```mermaid
flowchart TD
    Body["Body (StaticMeshComponent)"] --> SFL["SuspensionFrontLeft<br/>Location = Mount (см), NoCollision"]
    Body --> SFR["SuspensionFrontRight<br/>Location = Mount (см), NoCollision"]
    Body --> SBL["SuspensionBackLeft<br/>Location = Mount (см), NoCollision"]
    Body --> SBR["SuspensionBackRight<br/>Location = Mount (см), NoCollision"]
    SFL --> WFL["WheelFrontLeft<br/>Location = (0, 0, 0), NoCollision"]
    SFR --> WFR["WheelFrontRight<br/>Location = (0, 0, 0), NoCollision"]
    SBL --> WBL["WheelBackLeft<br/>Location = (0, 0, 0), NoCollision"]
    SBR --> WBR["WheelBackRight<br/>Location = (0, 0, 0), NoCollision"]
```

---

## 3. Оптика автомобиля: светящиеся слоты и реальные источники света

В Unreal Engine и CCD 2.0 внешнее освещение состоит из **двух разных частей**:
1. **Светящаяся геометрия фары/фонаря** (визуально загорается сама лампочка на кузове) — управляется через **имена слотов материалов (`Material Slot Name`)** на меше кузова.
2. **Реальный источник света** (светит на асфальт, стены и знаки) — отдельные компоненты **`SpotLight`** на Акторе с **`ControlBlock` `Light`**.

### 3.1. Светящиеся элементы на кузове (`MI_Mod_Emissive_Beam`)

Для каждого типа ламп на 3D-модели кузова должен быть свой **отдельный Material ID (слот материала)**.
1. Создайте `Material Instance` от **`MI_Mod_Emissive_Beam`**. Цвет лампы в выключенном состоянии задаётся через `Albedo_texture`, цвет свечения — через `Emissive`-текстуру.

![Настройка параметров MI_Mod_Emissive_Beam](./images/m2_mat_emissive_beam.png)

2. Откройте Static Mesh кузова (`Body`) двойным кликом → в панели **Details → Material Slots** назначьте созданные материалы и **переименуйте поле `Slot Name`** строго по таблице ниже:

> [!IMPORTANT]
> Игре важно именно поле **`Slot Name`** внутри Static Mesh, а не имя файла `MI_*` в Content Browser!

| Обязательное имя слота (`Slot Name`) | Назначение |
| --- | --- |
| `LowBeam` | Лампа ближнего света |
| `HighBeam` | Лампа дальнего света |
| `ParkingLights` | Лампа габаритных огней |
| `FrontFogLights` | Лампа переднего противотуманного огня |
| `RearFogLights` | Лампа заднего противотуманного огня |
| `StopLight` | Лампа стоп-сигнала |
| `ReverseLight` | Лампа заднего хода |
| `LeftTurnLight` | Лампа левого указателя поворота |
| `RightTurnLight` | Лампа правого указателя поворота |
| `LicensePlates` | Лампочки подсветки номерного знака |

### 3.2. Реальные источники света (`BP_ExportSpotLight` / `SpotLightComponent`)

#### Шаг 1. Создаём переиспользуемые компоненты света (удобно для левой и правой фары)
В папке `MyFirstCar/Blueprints/` рекомендуется заранее создать Blueprint-компоненты для каждого типа фар:
- Для **передних фар (ближний и дальний свет)** создавайте Blueprint Class с родительским классом **`BP_ExportSpotLight`** (лежит в `Content/Common/Player/BP_ExportSpotLight`).
- Для **остальных огней** (задний ход, стоп-сигналы, поворотники) можно использовать любой Light Component, но рекомендуется обычный **`SpotLightComponent`**.

![Пример заранее подготовленных компонентов света в CieBensVGruppe](./images/m2_light_components_list.png)

![Выбор родительского класса BP_ExportSpotLight](./images/m2_light_export_spotlight.png)

#### Шаг 2. Настройка светового пятна (`LFM_VehicleLightSpot`) и яркости
Рисунок светового пятна на дороге задаёт текстура маски в материале **`LFM_VehicleLightSpot`**.

1. Для каждого типа света (ближний, дальний, задний ход, стоп-сигналы) создайте в папке `MyFirstCar/Materials/Lights/` отдельный `Material Instance` от **`LFM_VehicleLightSpot`**. Родительский материал находится в `Content/Common/MasterMaterials/VehicleMaterials/ModMaterials/Lights/`.
2. Откройте созданный `Material Instance` двойным кликом.
3. В панели **Details → Parameter Groups → Global Texture Parameter Values** поставьте **галочку слева от параметра `Texture`**. В поле справа выберите текстуру маски для этого типа света из таблицы ниже.
4. Нажмите **Save**.

![Ближний свет — галочка Texture установлена, выбрана текстура T_LightSpot_LowBeam](./images/m2_light_spot_texture.png)

Готовые маски световых пятен находятся в папке **`Content/Common/MasterMaterials/VehicleMaterials/StokTexture/Lights/`**.

| Тип света | Пример имени `Material Instance` | Текстура (`Texture`) |
| --- | --- | --- |
| Ближний свет | `LFMI_MyFirstCar_LowBeam` | `T_LightSpot_LowBeam` |
| Дальний свет | `LFMI_MyFirstCar_HighBeam` | `T_LightSpot_HighBeam` |
| Задний ход | `LFMI_MyFirstCar_ReverseLight` | `T_LightSpot_ReverseLight` |
| Стоп-сигналы | `LFMI_MyFirstCar_StopLight` | `T_LightSpot_StopLights` |

> [!TIP]
> Если у левой и правой фары одинаковый рисунок светового пятна, назначьте обеим фарам один и тот же `Material Instance`.
>
> Если вы используете собственную текстуру маски, откройте её и установите **`Compression Settings = Alpha`**.

5. Откройте Blueprint-компонент источника света, созданный на шаге 1. В поле **`Light Function Material`** назначьте соответствующий `Material Instance` (`LFMI_*`).
6. Нажмите **Compile** и **Save**.

Ориентировочные значения параметров из эталонного `CieBensVGruppe`:

| Тип фонаря | Intensity Units | Intensity | Attenuation Radius | Inner / Outer Cone Angle | Shadow Bias |
| --- | --- | --- | --- | --- | --- |
| Ближний свет (`LowBeam`) | `Candelas` | `8000.0 cd` | `2500.0` | `0.0 / 36.0` | `0.1` |
| Дальний свет (`HighBeam`) | `Candelas` | `2500.0 cd` | `10000.0` | `0.0 / 60.0` | `0.1` |
| Задний ход (`ReverseLight`) | `Candelas` | `100.0 cd` | `400.0` | `0.0 / 60.0` | — |
| Стоп-сигнал (`StopLight`) | `Candelas` | `30.0 cd` | `300.0` | `0.0 / 60.0` | — |

![Параметры яркости, радиуса и Light Function Material для источников света](./images/m2_light_spot_params.png)

#### Шаг 3. Расстановка на Акторе и ориентация
1. Откройте ваш Актор `V_<ИмяМода>`, добавьте созданные компоненты света к `Body` (или к `DefaultSceneRoot`) и расположите их точно на месте фар/фонарей.
2. **Важно для световых пятен из шаблонного проекта:** соблюдайте ориентацию локальных осей компонента света как на скриншоте ниже — **ось `Y` (зелёная) направлена вниз, ось `Z` (синяя) — в сторону**, ось `X` (красная) — по направлению луча света.

![Правильная ориентация локальных осей источников света](./images/m2_light_orientation.png)

#### Шаг 4. Привязка к физике через `ControlBlock` `Light`
На **каждом** источнике света добавьте `Asset User Data → Control Asset Data`:
- Имя `Control Block`: **`Light`**
- Свойство в `Properties`:
  - Имя: **`PhysicsOutput`**
  - Тип: **`Control Property String Array`**
  - В `Values` добавьте одно или несколько имён выходных каналов физики (типа `float`), управляющих яркостью этого источника:

![Настройка ControlBlock Light с массивом PhysicsOutput](./images/m2_light_cb.png)

| Значение в `PhysicsOutput` | Чем управляет |
| --- | --- |
| `LowBeamIntensity` | Ближний свет |
| `HighBeamIntensity` | Дальний свет |
| `ParkingLightsIntensity` | Габаритные огни |
| `FrontFogLightsIntensity` | Передние противотуманные фары |
| `RearFogLightsIntensity` | Задние противотуманные фонари |
| `StopLightIntensity` | Стоп-сигналы |
| `ReverseLightIntensity` | Фонари заднего хода |
| `LeftTurnLightIntensity` | Левые указатели поворота |
| `RightTurnLightIntensity` | Правые указатели поворота |
| `LicensePlatesIntensity` | Подсветка номерного знака |

> [!TIP]
> Не забудьте убедиться, что в `Vehicle.ini` в секции `[CarElectrics]` у всех используемых фонарей прописано положительное сопротивление (`*_Resistance > 0`) — подробнее см. [VehicleLib_HTML/04_Components_Electrics.html](../VehicleLib_MD/04_Components_Electrics.md).

---

## 4. Автомобильные номера (`LicensePlates`)

Игровые номера генерируются и подставляются игрой автоматически:
1. На меше номерной таблички задайте **`Slot Name = LicensePlates`**.
2. **Сам материал в слот можно не назначать (оставить пустым)** — игра автоматически заменит его динамическим материалом номерного знака. *(Материал `MI_Mod_LicensePlate` в папке `ModMaterials` для модов не используется.)*
3. UV-развёртка таблички должна заполнять квадрат `0..1` точно так, как показано на примере ниже.
4. **Самый быстрый способ:** просто скопируйте уже готовую плашку номера `SM_CieBensVGruppe_LicensePlate` из `Plugins/Mods Content/CieBensVGruppe/Meshes/` и разместите её на переднем и заднем бамперах вашего Актора (с `NoCollision`).

![Требуемая UV-развёртка для автомобильного номерного знака](./images/m2_license_plate_uv.png)

> [!TIP]
> **Проверьте ориентацию UV-развёртки!** Убедитесь, что текстура номерного знака отображается правильно, без поворота и зеркального отражения. Для проверки можно временно назначить тестовую текстуру с текстом или цифрами.

---

## 5. Взаимодействие с игровым миром

Эти 3 компонента не обязательны для базового старта, но необходимы, чтобы автомобиль полноценно работал со всеми механиками симулятора (АЗС, внутриигровые триггеры, дождь).

### 5.1. Зона взаимодействия с внешним миром (`LogicBox`)
Нужна, чтобы интерактивные объекты, шлагбаумы, парковочные зоны и внутриигровые триггеры корректно определяли габариты вашего автомобиля.
1. В Акторе `V_<ИмяМода>` добавьте компонент **`Box Collision`** (`+ Add → Box Collision`).
2. Подогните его **`Location`**, **`Rotation`** и **`Box Extent`** так, чтобы параллелепипед плотно охватывал габариты вашего автомобиля.
3. Добавьте на него `ControlBlock` с именем **`LogicBox`** (свойств добавлять не нужно).

![Настройка BoxCollision для зоны взаимодействия LogicBox](./images/m2_logicbox_mesh.png)

### 5.2. Топливный бак (`FuelTank`)
Для корректной работы заправки на АЗС необходимо указать расположение заливной горловины, сторону топливного лючка и объём топливного бака.
1. В Акторе `V_<ИмяМода>` добавьте **`SceneComponent`** (`+ Add → Scene`) и прикрепите его к компоненту с **нулевыми трансформами относительно корня** (например, напрямую к `DefaultSceneRoot` или `Body`).
2. Выставьте **`Location`** компонента в месте расположения заливной горловины вашего автомобиля.
3. Сторону расположения топливного лючка игра определяет по **`Forward Vector`** компонента (локальная ось `+X`). Поверните компонент так, чтобы его ось `+X` была направлена наружу от кузова:
   - **Лючок слева** — `Rotation Z = -90°`.
   - **Лючок справа** — `Rotation Z = 90°`.
4. Добавьте на компонент `ControlBlock` с именем **`FuelTank`** (свойств добавлять не нужно).
5. В файле **`Vehicle.ini`** вашего мода в секции `[FuelTank]` задайте объём топливного бака в литрах. Например, для бака объёмом 70 литров:

   ```ini
   [FuelTank]
   Volume = 70
   ```

### 5.3. Исключение капель дождя из салона (`RainBlocker`)
Чтобы капли падающего дождя не пролетали сквозь крышу внутрь салона:
1. Создайте в 3D-редакторе очень простой замкнутый меш-коробку, **слегка больше самого автомобиля** по объёму (или скопируйте и адаптируйте `SM_CieBensVGruppe_RainBlocker`). Импортируйте без коллизии.
2. Добавьте его как `StaticMeshComponent` на Актор автомобиля (`NoCollision`, `Receives Decals = False`).
3. Для удобства работы в редакторе назначьте ему каркасный материал **`MM_Wireframe`** (`Content/Common/MasterMaterials/System/MM_Wireframe`) — он не будет закрывать машину во вьюпорте, а в игре блокер невидим.
4. Добавьте на компонент `ControlBlock` с именем **`RainBlocker`** (без свойств).

![Упрощённый меш RainBlocker с материалом MM_Wireframe вокруг автомобиля](./images/m2_rainblocker_mesh.png)

![Добавление ControlBlock RainBlocker](./images/m2_rainblocker_cb.png)

---

**Следующий шаг:** переходите к **[Модулю 3. Салон, приборная панель, камеры и посадка водителя](./03_Interior_Dashboard_Cameras_Seats.md)**, чтобы оживить интерьер автомобиля и вид от первого лица.
