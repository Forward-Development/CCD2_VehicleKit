# Module 6. Specifications & Physics Tuning

**Navigation:** [README](./README.md) | [01. Minimal Car](./01_Minimal_Car_QuickStart.md) | [02. Exterior, Lights & World](./02_Exterior_Lights_and_World.md) | [03. Interior, Dashboard & Cameras](./03_Interior_Dashboard_Cameras_Seats.md) | [04. Mirrors & Wipers](./04_Mirrors_and_Wipers.md) | [05. Sounds & FMOD](./05_Sounds_and_FMOD.md) | **06. Specifications & Physics Tuning** | [07. Custom Blueprint Logic](./07_Custom_Blueprint_Logic.md) | [08. Vehicle Interface Reference](./08_Vehicle_Interfaces.md) | [09. Localization](./09_Localization.md) | [10. Cheat Sheet & Final Checklist](./10_Cheat_Sheet_and_Final_Checklist.md)

---

In this module, you’ll add specifications to the vehicle card, configure switchable options, and learn how to tune the physics model in `VehicleLib`.

---

## 1. Advanced Specifications in `DA_<ModName>` (`PDA_PrototypedVehicleSpecification`)

You already set up the core fields (`Name`, `Image`, `Class`, `EngineTypes`, `TransmissionTypes`, `ColorPresets`) in [Module 1](./01_Minimal_Car_QuickStart.md#step-6-creating-the-vehicle-specification-pda_prototypedvehiclespecification). Under the **Custom** section, two more powerful lists are available:

### 1.1. Vehicle Card Info (`CustomSpecifications`)
Displays cosmetic spec entries (drivetrain, top speed, payload capacity, horsepower, etc.) directly on the vehicle's garage card.
- Currently, the **first 5 entries** in `CustomSpecifications` are displayed on the card.
- Each entry has a `Name` (label) and a `Value`.

![Configuring CustomSpecifications inside the Data Asset](./images/m6_custom_specs_ue.png)

![How CustomSpecifications appear on the in-game vehicle card](./images/m6_custom_specs_card.png)

### 1.2. Functional Switchable Options (`MultiSpecifications`)
Works just like `TransmissionTypes`, allowing players to **switch your custom physics options right from the in-game vehicle setup menu** — for example, tire types (summer/winter/sport), multiple engines, suspension trims, or tuning packages!

How to wire `MultiSpecifications` to physics:
1. In **`DA_<ModName>` → `MultiSpecifications`**, add a new specification (e.g., `Name = "Tire Type"`), populate its `Values` array (e.g., `Summer`, `Sport`), enable **`Bound to Option`** on each value, and fill in **`Option Name`** and **`Option Value`**.
2. In your mod folder's **`options.xml`**, declare an option with matching names (set `SetSchema="false"`, since only one option — usually `TransmissionType` — may have `SetSchema="true"`):
```xml
<Option Name="TireType" SetSchema="false">
    <OptionValue Value="Summer" />
    <OptionValue Value="Sport" />
</Option>
```
3. In **`Vehicle.ini`**, add override sections formatted as `[ComponentName.OptionName.OptionValue]`:
```ini
[WheelFrontLeft.TireType.Sport]
FrictionCoeff = 1.15
```
4. Any `MultiSpecifications` bound to options **automatically appear** in the vehicle's in-game customization menu!

![Configuring MultiSpecifications with Bound to Option](./images/m6_multi_specs_ue.png)

![How MultiSpecifications appear in the in-game vehicle settings menu](./images/m6_multi_specs_menu.png)

---

## 2. Deep Physics Tuning (`VehicleLib`)

Standard XML schemas and lookup tables live in the base project at:
- Schemas: **`Content/Common/Vehicles/MotorCars/Schemes/`** (`AwdAuto.xml`, `AwdManual.xml`, `FwdAuto.xml`, `FwdManual.xml`, `RwdAuto.xml`, `RwdManual.xml`)
- Curve tables: **`Content/Common/Vehicles/MotorCars/Tables/`** (`SpringProgression.csv`, `EngineVibration.csv`, `WheelForceLat.csv`, `WheelForceLon.csv`, etc.)

> [!IMPORTANT]
> **Rule for editing schemas and curve tables:**
> Never edit files inside `Content/Common/Vehicles/MotorCars/` — changes there will NOT be packed into your `.pak`!
> To customize any schema or curve table, **copy it into your mod folder** `Plugins/Mods/Content/<ModName>/` and point to it using `../Plugins/Mods/Content/<ModName>/<File>` in `Vehicle.ini` / `options.xml`.

For the full engineering reference covering all 46 physics component classes, tuning formulas, and I/O channels, see **`VehicleLib_MD`**:
- **[README (VehicleLib)](../VehicleLib_MD/README.md)** — file architecture, component index, and units
- **[00. Physics Quick Start](../VehicleLib_MD/00_Quick_Start.md)** — mass, CoM, suspension, `Engine.csv`, gearbox formulas, and 5 verification tests
- **[01. Architecture & Configs](../VehicleLib_MD/01_Architecture_and_Config.md)** — custom XML schemas (e.g., `EngineDiesel + Turbocharger`) and `.csv` formats
- **[02. Named I/O & States](../VehicleLib_MD/02_Named_IO_and_States.md)** — all `*Intensity` channels, inputs, and states
- **[03. TorqueTrain](../VehicleLib_MD/03_Components_TorqueTrain.md)** — engines, starter, clutch, torque converter, gearboxes, differentials, brakes, tires
- **[04. Electrics](../VehicleLib_MD/04_Components_Electrics.md)** — circuits, battery, `CarElectrics`
- **[05. Chassis & Subsystems](../VehicleLib_MD/05_Components_Chassis_and_Subsystems.md)** — suspension, steering, turbocharger, aerodynamics, ABS/TCS

---

Continue to **[Module 7. Custom Blueprint Logic](./07_Custom_Blueprint_Logic.md)** to access vehicle physics from Blueprint and animate the ignition key.
