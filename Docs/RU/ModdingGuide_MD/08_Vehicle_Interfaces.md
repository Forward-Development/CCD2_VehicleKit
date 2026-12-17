# Модуль 8. Справочник интерфейсов

**Навигация:** [README](./README.md) | [01. Минимальный автомобиль](./01_Minimal_Car_QuickStart.md) | [02. Экстерьер, свет и мир](./02_Exterior_Lights_and_World.md) | [03. Салон, приборка и камеры](./03_Interior_Dashboard_Cameras_Seats.md) | [04. Зеркала и дворники](./04_Mirrors_and_Wipers.md) | [05. Звуки и FMOD](./05_Sounds_and_FMOD.md) | [06. Спецификации и настройка физики](./06_Advanced_Specs_Logic_and_Reference.md) | [07. Пользовательская логика](./07_Custom_Blueprint_Logic.md) | **08. Справочник интерфейсов** | [09. Локализация](./09_Localization.md) | [10. Шпаргалка и финальная проверка](./10_Cheat_Sheet_and_Final_Checklist.md)

---

Оба интерфейса доступны на Pawn автомобиля игрока. Как получить Pawn из компонента и обработать изменение `Ignition`, показано в [Модуле 7](./07_Custom_Blueprint_Logic.md).

**[1. Справочник VehicleInterface](#1-справочник-vehicleinterface)** — автомобиль, инициализация физики и присоединённые транспортные средства.

**[2. Справочник VehiclePhysicsInterface](#2-справочник-vehiclephysicsinterface)** — детали, колёса, каналы физики, состояния и столкновения.

---

## 1. Справочник VehicleInterface

В таблицах приведены названия нод Blueprint. В заголовочном файле `VehicleInterface.h` интерфейс объявлен как `UVehicleInterface`, а его функции — в `IVehicleInterface`.

- [1.1. Основные функции](#11-основные-функции)
- [1.2. Инициализация физики](#12-инициализация-физики)
- [1.3. Присоединённые транспортные средства](#13-присоединённые-транспортные-средства)

### 1.1. Основные функции

| Функция | Параметры | Результат | Описание |
| --- | --- | --- | --- |
| `Get Actor` | — | `Actor` | Возвращает Актор автомобиля. |
| `Get Root Mesh` | — | `Mesh Component` | Возвращает основной меш автомобиля. |
| `Get Transform` | — | `Transform` | Возвращает положение, вращение и масштаб автомобиля. |
| `Get Physics` | — | `Vehicle Physics Interface` | Возвращает интерфейс физики автомобиля. |
| `Has Valid Physics` | — | `Boolean` | Проверяет готовность физической модели. |
| `Is Ghost` | — | `Boolean` | Проверяет, находится ли автомобиль в режиме призрака (Ghost). |

### 1.2. Инициализация физики

| Функция | Параметры | Результат | Описание |
| --- | --- | --- | --- |
| `Subscribe on Physics Initialized` | `Event` (FOnPhysicsInitializedAction) | — | Вызывает обработчик при инициализации физики. |
| `Unsubscribe on Physics Initialized` | `Event` (FOnPhysicsInitializedAction) | — | Отменяет подписку на инициализацию физики. |

Если **Has Valid Physics** возвращает `True`, физика уже доступна. В противном случае можно подписаться на инициализацию. Делегат `FOnPhysicsInitializedAction` передаёт параметр `Physics` типа `Vehicle Physics Interface`.

### 1.3. Присоединённые транспортные средства

| Функция | Параметры | Результат | Описание |
| --- | --- | --- | --- |
| `Get Master` | — | `Vehicle Interface` | Возвращает ведущее транспортное средство. |
| `Get Attachments` | — | `Vehicle Interface[]` | Возвращает массив присоединённых транспортных средств. |
| `Attach` | `Attachment` (Vehicle Interface), `Config Name` (String) | — | Присоединяет транспортное средство по указанной конфигурации. |
| `Detach` | `Attachment` (Vehicle Interface) | — | Отсоединяет указанное транспортное средство. |
| `Subscribe on Attach` | `On Attach Action` (FOnAttachSignature) | — | Подписывается на присоединение. |
| `Unsubscribe on Attach` | `On Attach Action` (FOnAttachSignature) | — | Отменяет подписку на присоединение. |
| `Subscribe on Detach` | `On Attach Action` (FOnAttachSignature) | — | Подписывается на отсоединение. |
| `Unsubscribe on Detach` | `On Attach Action` (FOnAttachSignature) | — | Отменяет подписку на отсоединение. |

> [!NOTE]
> Оба события вызываются только на ведущем транспортном средстве. Делегат `FOnAttachSignature` передаёт две ссылки типа `Vehicle Interface`. `Master` — ведущее транспортное средство, `Slave` — присоединяемое или отсоединяемое.

---

## 2. Справочник VehiclePhysicsInterface

В `VehiclePhysicsInterface.h` объявлены интерфейс `UVehiclePhysicsInterface`, его функции в `IVehiclePhysicsInterface` и две структуры данных.

- [2.1. Общая информация](#21-общая-информация)
- [2.2. Детали автомобиля (Details)](#22-детали-автомобиля-details)
- [2.3. Физические параметры деталей](#23-физические-параметры-деталей)
- [2.4. Колёса автомобиля](#24-колёса-автомобиля)
- [2.5. Входные каналы (Input)](#25-входные-каналы-input)
- [2.6. Подписка на изменение входных каналов](#26-подписка-на-изменение-входных-каналов)
- [2.7. Выходные каналы (Output)](#27-выходные-каналы-output)
- [2.8. Состояния компонентов (State)](#28-состояния-компонентов-state)
- [2.9. Столкновения автомобиля](#29-столкновения-автомобиля)

### 2.1. Общая информация

| Функция | Параметры | Результат | Описание |
| --- | --- | --- | --- |
| `Get Vehicle` | — | `Vehicle Interface` | Возвращает интерфейс автомобиля, которому принадлежит физическая модель. |
| `Get Options` | — | `Map<String, String>` | Возвращает пары «имя — значение» опций, использованных при создании физической модели. |
| `Is Simulation Started` | — | `Boolean` | Проверяет, запущена ли симуляция. |
| `Is Frozen` | — | `Boolean` | Проверяет, заморожена ли симуляция. |

**VehicleLib** · [Комплектации и options.xml](../VehicleLib_MD/01_Architecture_and_Config.md#22-система-комплектаций-optionsxml-и-переопределение-секций-в-vehicleini)

### 2.2. Детали автомобиля (Details)

| Функция | Параметры | Результат | Описание |
| --- | --- | --- | --- |
| `Get Detail Count` | — | `Integer` | Количество деталей автомобиля. |
| `Get Detail Index` | `Detail Name` (Name) | `Integer` | Находит деталь по имени. Возвращает `-1`, если имя не найдено. |
| `Get Detail Name` | `Detail Index` (Integer) | `Name` | Возвращает имя детали по индексу. |
| `Get Root Detail Index` | — | `Integer` | Индекс корневой физической детали. |
| `Is Detail Physical` | `Detail Index` (Integer) | `Boolean` | Проверяет, представлена ли деталь в физической симуляции. |
| `Get Detail Transform` | `Detail Index` (Integer) | `Transform` | Трансформация детали в мировых координатах. |
| `Get Detail Local Bounds` | `Detail Index` (Integer) | `Box Sphere Bounds` | Границы детали в локальных координатах. |
| `Get Detail Mesh` | `Detail Index` (Integer) | `Mesh Component` | Компонент меша указанной детали. |

> [!TIP]
> Если вы регулярно обращаетесь к одной детали, найдите её через **Get Detail Index** один раз и сохраните индекс. Перед использованием убедитесь, что результат отличается от `-1`.

### 2.3. Физические параметры деталей

Эти функции доступны для физических деталей. Проверьте индекс через **Is Detail Physical**. В параметрах `Detail` и `Detail Index` указывается индекс детали.

| Функция | Параметры | Результат | Описание |
| --- | --- | --- | --- |
| `Get Detail Mass` | `Detail Index` (Integer) | `Double` | Масса детали в килограммах. |
| `Get Detail Com` | `Detail Index` (Integer) | `Vector` | Положение центра масс в мировых координатах. |
| `Get Detail Com Offset` | `Detail Index` (Integer) | `Vector` | Смещение центра масс в локальных координатах. |
| `Set Detail Com Offset` | `Offset` (Vector), `Detail Index` (Integer) | — | Задаёт локальное смещение центра масс. |
| `Get Detail Linear Velocity` | `Detail Index` (Integer) | `Vector` | Линейная скорость центра масс в мировых координатах, см/с. |
| `Set Detail Linear Velocity` | `Velocity` (Vector), `Detail` (Integer) | — | Задаёт линейную скорость центра масс в мировых координатах, см/с. |
| `Get Detail Angular Velocity` | `Detail Index` (Integer) | `Vector` | Угловая скорость вокруг центра масс в мировых координатах, рад/с. |
| `Set Detail Angular Velocity` | `Velocity` (Vector), `Detail` (Integer) | — | Задаёт угловую скорость в мировых координатах, рад/с. |

> [!NOTE]
> **Get Detail Linear Velocity** возвращает вектор в см/с. Выходной канал `Speed` возвращает скорость автомобиля в м/с.

### 2.4. Колёса автомобиля

| Функция | Параметры | Результат | Описание |
| --- | --- | --- | --- |
| `Get Wheel Count` | — | `Integer` | Количество колёс автомобиля. |
| `Get Wheel Contact` | `Wheel Index` (Integer) | `Wheel Contact` | Данные о контакте колеса с поверхностью. |
| `Get Wheel Transform` | `Wheel Index` (Integer) | `Transform` | Мировая трансформация колеса с учётом системы координат Unreal Engine. |
| `Get Wheel Radius` | `Wheel Index` (Integer) | `Double` | Радиус колеса. |
| `Get Wheel Width` | `Wheel Index` (Integer) | `Double` | Ширина колеса. |
| `Get Wheel Detail Index` | `Wheel Index` (Integer) | `Integer` | Индекс детали, связанной с колесом. |

**VehicleLib** · [Подвеска и рулевое управление](../VehicleLib_MD/05_Components_Chassis_and_Subsystems.md#1-подвеска-и-рулевое-управление)

#### Структура Wheel Contact (`FWheelContact`)

Для просмотра полей результата **Get Wheel Contact** используйте **Break Wheel Contact** или **Split Struct Pin**.

| Поле | Тип | Описание |
| --- | --- | --- |
| `Has Contact` | `Boolean` | Есть ли контакт с поверхностью. |
| `Position` | `Vector` | Положение точки контакта. |
| `Rotation` | `Rotator` | Ориентация плоскости контакта. Ось `X` направлена вперёд, `Z` — вверх по подвеске. |
| `Material` | `Physical Material` | Физический материал поверхности. |
| `Force` | `Vector` | Сила, передаваемая колесом на подвеску, в локальных координатах колеса. |
| `Torque` | `Vector` | Момент, передаваемый колесом на подвеску, в локальных координатах колеса. |
| `Slip Velocity` | `Vector` | Скорость скольжения. `X` — продольная, `Y` — поперечная составляющая, `Z = 0`. |
| `Burnout Power` | `Vector` | Вектор скольжения в плоскости контакта. Длина соответствует энергии, выделяемой за секунду. |
| `Contact Patch Area` | `Double` | Текущая площадь пятна контакта. |

> [!TIP]
> Перед обработкой данных проверьте `Has Contact`. По `Material` и `Slip Velocity` можно подобрать эффект для конкретного покрытия и интенсивности скольжения.

### 2.5. Входные каналы (Input)

| Функция | Параметры | Результат | Описание |
| --- | --- | --- | --- |
| `Get Input Bool` | `Name` (String) | `Boolean` | Читает логическое значение входа. |
| `Get Input Int` | `Name` (String) | `Integer` | Читает целочисленное значение входа. |
| `Get Input Double` | `Name` (String) | `Double` | Читает вещественное значение входа. |
| `Set Input Bool` | `Name` (String), `Input` (Boolean) | — | Задаёт логическое значение входа. |
| `Set Input Int` | `Name` (String), `Input` (Integer) | — | Задаёт целочисленное значение входа. |
| `Set Input Double` | `Name` (String), `Input` (Double) | — | Задаёт вещественное значение входа. |
| `Has Input` | `Name` (String) | `Boolean` | Проверяет наличие канала любого типа. |
| `Has Input Bool` | `Name` (String) | `Boolean` | Проверяет наличие входа типа Boolean. |
| `Has Input Int` | `Name` (String) | `Boolean` | Проверяет наличие входа типа Integer. |
| `Has Input Double` | `Name` (String) | `Boolean` | Проверяет наличие входа типа Real. |

| Функция | Name | Значение |
| --- | --- | --- |
| `Get Input Int` | `Ignition` | Положение ключа зажигания |
| `Get Input Double` | `Accelerator` | Положение педали газа |
| `Get Input Double` | `Brake` | Положение педали тормоза |
| `Get Input Double` | `Steering` | Положение рулевого управления |

**VehicleLib** · [Входные каналы](../VehicleLib_MD/02_Named_IO_and_States.md#21-входные-каналы-inputelements-и-inputprocessors--один-вход-на-строку)

### 2.6. Подписка на изменение входных каналов

| Функция | Параметры | Результат | Описание |
| --- | --- | --- | --- |
| `Subscribe on Input Bool` | `Name` (String), `Event` (FOnInputBoolChange) | — | Подписывается на изменение входа типа Boolean. |
| `Subscribe on Input Int` | `Name` (String), `Event` (FOnInputIntChange) | — | Подписывается на изменение входа типа Integer. |
| `Subscribe on Input Double` | `Name` (String), `Event` (FOnInputDoubleChange) | — | Подписывается на изменение входа типа Real. |
| `Unsubscribe on Input Bool` | `Name` (String), `Event` (FOnInputBoolChange) | — | Отменяет подписку на вход типа Boolean. |
| `Unsubscribe on Input Int` | `Name` (String), `Event` (FOnInputIntChange) | — | Отменяет подписку на вход типа Integer. |
| `Unsubscribe on Input Double` | `Name` (String), `Event` (FOnInputDoubleChange) | — | Отменяет подписку на вход типа Real. |

Каждый обработчик получает `Vehicle` типа `Vehicle Interface`, предыдущее значение `Prev` и новое значение `Curr`. Тип обоих значений определяется делегатом. Для отмены подписки передайте то же имя канала и тот же обработчик.

| Делегат | Prev / Curr |
| --- | --- |
| `FOnInputBoolChange` | `Boolean` |
| `FOnInputIntChange` | `Integer` |
| `FOnInputDoubleChange` | `Double` |

### 2.7. Выходные каналы (Output)

| Функция | Параметры | Результат | Описание |
| --- | --- | --- | --- |
| `Get Output Bool` | `Name` (String) | `Boolean` | Читает логическое значение выхода. |
| `Get Output Int` | `Name` (String) | `Integer` | Читает целочисленное значение выхода. |
| `Get Output Double` | `Name` (String) | `Double` | Читает вещественное значение выхода. |
| `Has Output` | `Name` (String) | `Boolean` | Проверяет наличие канала любого типа. |
| `Has Output Bool` | `Name` (String) | `Boolean` | Проверяет наличие выхода типа Boolean. |
| `Has Output Int` | `Name` (String) | `Boolean` | Проверяет наличие выхода типа Integer. |
| `Has Output Double` | `Name` (String) | `Boolean` | Проверяет наличие выхода типа Real. |

| Функция | Name | Значение |
| --- | --- | --- |
| `Get Output Double` | `Speed` | Скорость автомобиля, м/с |
| `Get Output Double` | `RPM` | Обороты двигателя, об/мин |
| `Get Output Double` | `Voltage` | Напряжение в цепи зажигания, В |

> [!NOTE]
> Чтобы получить скорость в км/ч, умножьте `Speed` на `3.6`. Чтение выходов присоединённых транспортных средств пока не поддерживается.

**VehicleLib** · [Выходные каналы](../VehicleLib_MD/02_Named_IO_and_States.md#23-выходные-каналы-outputelements--один-выход-на-строку)

### 2.8. Состояния компонентов (State)

Доступные состояния задаются в секции `<StateElements>` XML-схемы. В `Name` укажите имя состояния, а в `State` — новое значение.

| Функция | Параметры | Результат | Описание |
| --- | --- | --- | --- |
| `Set State Bool` | `Name` (String), `State` (Boolean) | — | Задаёт логическое значение состояния. |
| `Set State Int` | `Name` (String), `State` (Integer) | — | Задаёт целочисленное значение состояния. |
| `Set State Double` | `Name` (String), `State` (Double) | — | Задаёт вещественное значение состояния. |

**VehicleLib** · [Состояния](../VehicleLib_MD/02_Named_IO_and_States.md#22-канал-состояний-stateelements--одно-состояние-на-строку)

### 2.9. Столкновения автомобиля

| Функция | Параметры | Результат | Описание |
| --- | --- | --- | --- |
| `Get Collisions` | — | `Collisions → Vehicle Collision Info[]` | Записывает текущие столкновения в выходной массив `Collisions`. |
| `Subscribe on Collision` | `Event` (FOnVehicleCollision) | — | Подписывается на столкновения автомобиля. |
| `Unsubscribe on Collision` | `Event` (FOnVehicleCollision) | — | Отменяет подписку на столкновения. |

Делегат `FOnVehicleCollision` передаёт автомобиль `Vehicle` типа `Vehicle Interface` и данные столкновения `Info` типа `Vehicle Collision Info`.

#### Структура Vehicle Collision Info (`FVehicleCollisionInfo`)

| Поле | Тип | Описание |
| --- | --- | --- |
| `Location` | `Vector` | Точка столкновения в мировых координатах. |
| `Normal` | `Vector` | Нормаль поверхности в точке столкновения. |
| `Accumulated Impulse` | `Vector` | Накопленный импульс с учётом нормальной составляющей и трения. |
| `Contact Delta Velocity` | `Vector` | Разность скоростей контактирующих точек. |
| `Penetration Depth` | `Double` | Глубина проникновения при контакте. |
| `Self Component` | `Primitive Component` | Компонент автомобиля, принявший удар. |
| `Other Component` | `Primitive Component` | Компонент, с которым столкнулся автомобиль. |

> [!TIP]
> Для эффекта удара используйте `Location` как точку появления эффекта, а `Normal` — для его ориентации. По `Self Component` можно определить, какая часть автомобиля участвовала в столкновении.

---

Перейдите к **[Модулю 9. Локализация автомобиля](./09_Localization.md)**, чтобы перевести название и характеристики автомобиля для карточки в меню.
