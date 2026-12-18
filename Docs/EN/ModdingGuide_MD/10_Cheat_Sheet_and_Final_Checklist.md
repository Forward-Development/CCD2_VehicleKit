# Module 10. Cheat Sheet & Final Checklist

**Navigation:** [README](./README.md) | [01. Minimal Car](./01_Minimal_Car_QuickStart.md) | [02. Exterior, Lights & World](./02_Exterior_Lights_and_World.md) | [03. Interior, Dashboard & Cameras](./03_Interior_Dashboard_Cameras_Seats.md) | [04. Mirrors & Wipers](./04_Mirrors_and_Wipers.md) | [05. Sounds & FMOD](./05_Sounds_and_FMOD.md) | [06. Specifications & Physics Tuning](./06_Advanced_Specs_Logic_and_Reference.md) | [07. Custom Blueprint Logic](./07_Custom_Blueprint_Logic.md) | [08. Vehicle Interface Reference](./08_Vehicle_Interfaces.md) | [09. Localization](./09_Localization.md) | **10. Cheat Sheet & Final Checklist**

---

Use this reference to check spellings in code, look up a `ControlBlock`, or find a parent material. Run through the final checklist before publishing your mod to the Steam Workshop.

[Code Names](#1-exact-spellings-in-code) | [ControlBlock](#2-complete-controlblock-table) | [Materials](#3-parent-material-reference-modmaterials) | [Checklist](#4-final-checklist-before-publishing-to-the-steam-workshop)

---

## 1. Exact Spellings in Code

> [!WARNING]
> The following identifiers are hardcoded in the engine exactly as shown — copy them **character for character**:
> - Wiper `ControlBlock`: **`Wippers`** *(double `p`)*
> - Suspension sound types: **`SuspentionSound_FR`**, **`SuspentionSound_FL`** *(spelled with `t`)*
> - Speedometer needle backlight slot: **`SpeedometrArrow`** *(no `e` after `t`)*
> - Parent materials: **`MI_Mod_Emissive_Ikons`** *(with `k`)*, **`MI_Mod_Stiches`** *(no `t`)*
> - Rear axle in Actor & `Vehicle.ini`: **`Back`** (`SuspensionBackLeft/Right`, `WheelBackLeft/Right`), **NOT** `Rear`!

---

## 2. Complete `ControlBlock` Table

| `ControlBlock` Name | Attached To | Properties (name, type, values) | Module |
| --- | --- | --- | :-: |
| **`Camera`** | `SceneComponent` / `CameraComponent` | `Type` (`String`: `ThirdPersonBack`, `ThirdPersonFront`, `FirstPerson`, `Windshield`, `TopDown`); opt. `ArmLength` (`Float`) | [1](./01_Minimal_Car_QuickStart.md), [3](./03_Interior_Dashboard_Cameras_Seats.md) |
| **`Ignore`** | Any component needed only in the editor | None. The game skips this component when spawning the vehicle. If the component and all its children are for editor use only, you can enable **`Details → Cooking → Is Editor Only`** instead of `Ignore`. | [1](./01_Minimal_Car_QuickStart.md), [3](./03_Interior_Dashboard_Cameras_Seats.md), [4](./04_Mirrors_and_Wipers.md#14-previewing-mirror-reflections-in-the-editor) |
| **`CarPaint`** *(opt.)* | `StaticMeshComponent` / `SkeletalMeshComponent` | opt. `Exclude` (`Bool`), `SlotNames` (`StringArray`: explicit `Material Slot Name` list for painting) | [2](./02_Exterior_Lights_and_World.md) |
| **`Light`** | `BP_ExportSpotLight` / `SpotLightComponent` | `PhysicsOutput` (`StringArray`: `LowBeamIntensity`, `HighBeamIntensity`, `StopLightIntensity`, etc.) | [2](./02_Exterior_Lights_and_World.md) |
| **`LogicBox`** | `BoxCollision` | *(none)* | [2](./02_Exterior_Lights_and_World.md) |
| **`FuelTank`** | `SceneComponent` *(under zero-transform parent)* | *(none)* | [2](./02_Exterior_Lights_and_World.md) |
| **`RainBlocker`** | `StaticMeshComponent` *(with `MM_Wireframe`)* | *(none)* | [2](./02_Exterior_Lights_and_World.md) |
| **`SteeringWheel`** | `StaticMeshComponent` *(under `InteriorObjects`)* | *(none)* | [3](./03_Interior_Dashboard_Cameras_Seats.md) |
| **`SpeedArrow`** | `StaticMeshComponent` *(needle at zero mark)* | `MaxAngle` (`Float`), `MaxValue` (`Float`) | [3](./03_Interior_Dashboard_Cameras_Seats.md) |
| **`RPMArrow`** | `StaticMeshComponent` *(needle at zero mark)* | `MaxAngle` (`Float`), `MaxValue` (`Float`) | [3](./03_Interior_Dashboard_Cameras_Seats.md) |
| **`FuelArrow`** | `StaticMeshComponent` *(needle at zero mark)* | `MaxAngle` (`Float`) | [3](./03_Interior_Dashboard_Cameras_Seats.md) |
| **`CoolantTemperatureArrow`** | `StaticMeshComponent` *(needle at zero mark)* | `MaxAngle` (`Float`), `MinValue` (`Float`), `MaxValue` (`Float`) | [3](./03_Interior_Dashboard_Cameras_Seats.md) |
| **`SalonLights`** | `SceneComponent` *(or copied `DashboardController`)* | Key = physics channel (`*Intensity`), value = `StringArray` of material slot names | [3](./03_Interior_Dashboard_Cameras_Seats.md) |
| **`Seats`** | `StaticMeshComponent` *(with `<Name>_Landing` sockets)* | `Names` (`StringArray`, e.g., `["Seat0"]`), opt. `DriverIndex` (`Int`, e.g., `0`) | [3](./03_Interior_Dashboard_Cameras_Seats.md) |
| **`CarToy`** | `SceneComponent` *(or `SM_Cosmonaft_Anim`)* | *(none)* | [3](./03_Interior_Dashboard_Cameras_Seats.md) |
| **`Mirror`** | `StaticMeshComponent` *(with `Camera` socket & UV1)* | opt. `FOV` (`Float`, rec. `20–40`) | [4](./04_Mirrors_and_Wipers.md) |
| **`Wippers`** *(double `p`!)* | `SkeletalMeshComponent` *(Animation Asset)* | `Side` (`String`: `Front` or `Rear`); opt. `WiperSockets` (`StringArray`: pairs `"UpperSocket:BottomSocket"`) | [4](./04_Mirrors_and_Wipers.md) |
| **`Window`** | `StaticMeshComponent` *(interior `Inner` glass with UV1, `AssetMeshBoundData` & `MI_Mod_Glass`)* | opt. `WiperSide` (`String`: `Front`, `Rear`), `DropsPixelsPerCm` (`Int`: `1..100`) | [4](./04_Mirrors_and_Wipers.md) |
| **`SoundEvent`** | `SceneComponent` | `Type` (`String`, req.); opt. `MinimumAttenuationDistance` / `MaximumAttenuationDistance` (`Float`); paired `Bank` (`String`) + `EventName` (`String`) | [5](./05_Sounds_and_FMOD.md) |

---

## 3. Parent Material Reference (`ModMaterials`)

Project folder: `Content/Common/MasterMaterials/VehicleMaterials/ModMaterials/`

| Material | Purpose |
| --- | --- |
| `MI_Mod_CarPaint` | Painted body panels (supports `Livery` texture with alpha mask; automatically registered for painting). |
| `MI_Mod_VehicleIcon` | Tintable vehicle preview icon for `Image` in `DA_<ModName>` (`BaseTexture` and `VehicleMask` parameters, **non-VT**). |
| `MI_Mod_Exterior` | Plastic, chrome, unpainted trim, wheel rims, brake calipers. |
| `MI_Mod_Tyre` | Rubber wheel tires. |
| `MI_Mod_Glass` | Vehicle windows and headlight lenses (clear or tinted). |
| `MI_Mod_Emissive_Beam` | Exterior illuminated elements (headlights, turn signals, brake lights). |
| `MI_Mod_Wipers` | Windshield wiper arms and blades. |
| `MI_Mod_Vehicle_Interior` | Cabin upholstery, dashboard, seats, and interior panels. |
| `MI_Mod_PanelGlass` | Instrument cluster protective glass. |
| `MI_Mod_Stiches` | Alpha-masked interior trim (seat stitching, steering wheel wrap). |
| `MI_Mod_Mirror` | Center rear-view mirror housing / dome. |
| `MI_Mod_Emissive_Ikons` | Illuminated dashboard warning icons. |
| `MI_Mod_Emissive_Panel` | Illuminated gauge elements (needles, scales). |
| `MI_Mod_Emissive_Saloon` | Backlit cabin buttons and switches (window switches, etc.). |
| `MI_Mod_LicensePlate` | **Not used** in mods (leave the `LicensePlates` slot empty; the game assigns its dynamic plate material automatically). |

---

## 4. Final Checklist Before Publishing to the Steam Workshop

- [ ] Each mod has its own `Plugins/Mods/Content/<ModName>/` folder for assets, configuration files, and sound banks. Names use Latin characters without spaces.
- [ ] Every 3D texture has `Virtual Texture Streaming` enabled (`VT` badge), UI preview/mask textures for `MI_Mod_VehicleIcon` have VT **disabled**, all `MRA` maps use `Compression Settings = Masks (no sRGB)`, and `LFM_VehicleLightSpot` beam textures use `Alpha`.
- [ ] Zero custom `Master Materials` are used — only `Material Instances` inheriting from `MI_Mod_*`.
- [ ] The Actor and every single component have `Scale = (1.0, 1.0, 1.0)`.
- [ ] Physical collision `BlockAllDynamic` is set **only** on `Body`; every other mesh (wheels, calipers, interior, glass, mirrors, wipers) uses `NoCollision` and has `Receives Decals` disabled.
- [ ] All paths in `Vehicle.ini` and `options.xml` point to `../Plugins/Mods/Content/<ModName>/...` or `Common/...`, with no spaces before semicolons `;`.
- [ ] All mirrors have a `Camera` socket, both mirrors and windows (`Window`) had `Generate UVs by Vertex Positions` executed (with Nanite disabled) and were saved; wipers have blade sockets and `WiperSockets` configured (for raindrop wiping).
- [ ] All UE assets are saved (`Ctrl + Shift + S`) and all Blueprints compiled cleanly (**Compile** with zero errors).
- [ ] Running `build_mod_dlc.bat` produced a separate `<ModName>.pak` in `Saved\DLC\Windows\`. The file selected for testing in `CityCarDriving2/Content/Paks/` and for publication matches the mod folder name.
- [ ] The vehicle was tested in daylight, at night (lights & dashboard), in rain (`RainBlocker`, window raindrops `Window` & wiper wiping), at a gas station (`FuelTank`), with menu color selection / paint shop repainting, and across all camera views.
- [ ] If the mod is [localized](./09_Localization.md), translations were compiled with **Compile Text** before packaging the `.pak`. The vehicle name and specifications have been checked in the game in all four languages.
