# Module 7. Custom Blueprint Logic

**Navigation:** [README](./README.md) | [01. Minimal Car](./01_Minimal_Car_QuickStart.md) | [02. Exterior, Lights & World](./02_Exterior_Lights_and_World.md) | [03. Interior, Dashboard & Cameras](./03_Interior_Dashboard_Cameras_Seats.md) | [04. Mirrors & Wipers](./04_Mirrors_and_Wipers.md) | [05. Sounds & FMOD](./05_Sounds_and_FMOD.md) | [06. Specifications & Physics Tuning](./06_Advanced_Specs_Logic_and_Reference.md) | **07. Custom Blueprint Logic** | [08. Vehicle Interface Reference](./08_Vehicle_Interfaces.md) | [09. Localization](./09_Localization.md) | [10. Cheat Sheet & Final Checklist](./10_Cheat_Sheet_and_Final_Checklist.md)

---

In this module, you’ll read vehicle physics data in Blueprint and respond to player input. The working example from `CieBensVGruppe` shows how the key turns smoothly when the player switches on the ignition and engages the starter.

- [1. Creating Custom Logic](#1-creating-custom-logic)
- [2. Accessing the Vehicle](#2-accessing-the-vehicle)
- [3. Working with VehicleLib Channels](#3-working-with-vehiclelib-channels)
- [4. Worked Example — Turning the Ignition Key](#4-worked-example--turning-the-ignition-key)

---

## 1. Creating Custom Logic

To add custom vehicle behavior, right-click in the **Content Browser**, select **Blueprint Class → Actor Component**, and add the component to `V_<ModName>`. An actor component can control an active spoiler, extra gauges, or wheel slip effects. For skeletal mesh animations, use an **Animation Blueprint**.

> [!CAUTION]
> **Keep custom logic out of the Vehicle Actor’s Event Graph.** Leave **Control Asset Data** empty on your custom `ActorComponent`. Assigning a `ControlBlock` lets the game handle it as a built-in component.

---

## 2. Accessing the Vehicle

At runtime, **the player’s vehicle Pawn already implements both interfaces**. Inside your `ActorComponent`, **Get Owner** returns this Pawn. Use it as the **Target** for interface calls.

### 2.1. VehicleInterface

Use this interface to access the vehicle itself. **Get Root Mesh** returns its main mesh, **Get Physics** provides the physics interface, and **Has Valid Physics** checks whether the physics model is ready. This interface also manages attached vehicles.

### 2.2. VehiclePhysicsInterface

Use this interface to read and set physics inputs, read outputs, set states, and subscribe to events. You can also query a part’s velocity, check wheel contact with the road, or respond to collisions.

![Calling VehicleInterface and VehiclePhysicsInterface functions](./images/m7_interfaces.png)

The screenshot shows two ways to call an interface. A successful **Cast To** gives you an interface reference you can reuse. A **Message** call (envelope icon) takes the Pawn directly. In either case, **Get Input Int** reads an integer physics input and **Get Root Mesh** returns the vehicle mesh.

> [!TIP]
> In an **Animation Blueprint**, use **Try Get Pawn Owner** to get the vehicle Pawn. **Get Owning Component** returns the skeletal mesh component itself. In the example below, it controls when the key animation updates.

**Function and event reference in Module 8** · [VehicleInterface](./08_Vehicle_Interfaces.md#1-vehicleinterface-reference) · [VehiclePhysicsInterface](./08_Vehicle_Interfaces.md#2-vehiclephysicsinterface-reference)

---

## 3. Working with VehicleLib Channels

Each channel in the physics XML has an external name and a data type. Use the external `Name` in the Blueprint **Name** field. For example, in `AwdAuto.xml` the input `Ignition` passes its value to the `IgnitionKey` component. Enter `Ignition` in **Get Input Int**.

| Channel | Purpose | Examples |
| --- | --- | --- |
| **Input** | Control inputs | `Ignition`, `Accelerator` |
| **Output** | Simulation outputs | `RPM`, `Speed` |
| **State** | Internal component states | Values defined in `<StateElements>` |

The channel type determines the function suffix. VehicleLib uses `Boolean` for `Bool`, `Integer` for `Int`, and `Real` for `Double`.

| VehicleLib | Blueprint | Input | Output |
| --- | --- | --- | --- |
| `Boolean` | `Boolean` | `Get Input Bool` | `Get Output Bool` |
| `Integer` | `Integer` | `Get Input Int` | `Get Output Int` |
| `Real` | `Double` | `Get Input Double` | `Get Output Double` |

Use **Get Input** for a single reading. To respond to changes, use the matching **Subscribe on Input** function. The ignition key only needs an event when its position changes, so there’s no need to poll `Ignition` on **Event Tick**.

**VehicleLib** · [Channel definitions](../VehicleLib_MD/02_Named_IO_and_States.md#1-structure-of-inputelements-inputprocessors-outputelements-and-stateelements-sections) · [Input channels](../VehicleLib_MD/02_Named_IO_and_States.md#21-input-channels-inputelements-and-inputprocessors--one-input-per-row) · [States](../VehicleLib_MD/02_Named_IO_and_States.md#22-state-channels-stateelements--one-state-per-row) · [Output channels](../VehicleLib_MD/02_Named_IO_and_States.md#23-output-channels-outputelements--one-output-per-row)

---

## 4. Worked Example — Turning the Ignition Key

Open `V_CieBensVGruppe` and locate the `StarterKey` component. The example assets are in `Plugins/Mods/Content/CieBensVGruppe/`.

| Asset | Purpose |
| --- | --- |
| `Meshes/SM_CieBensVGruppe_StarterKey` | Key skeletal mesh |
| `Meshes/SM_CieBensVGruppe_StarterKey_Skeleton` | Key skeleton |
| `Blueprints/ABP_StarterKey` | Key logic and animation |

### 4.1. Key Mesh

The key is a **Skeletal Mesh** with one bone, `Bone01`. Its rotation axis runs through the center of the lock. An offset axis would make the key swing in an arc. The vehicle’s skeletal mesh component uses `ABP_StarterKey` as its **Animation Blueprint**.

![Position of Bone01 relative to the ignition key](./images/m7_starter_key.png)

### 4.2. Reading the Key Position

The `Ignition` input is an `Integer`. In `ABP_StarterKey`, each of its three values corresponds to a different angle.

| Ignition | Key position | TargetRotate (Z) |
| --- | --- | --- |
| `0` | Off | 0° |
| `1` | Ignition on | 60° |
| `2` | Starter engaged | 90° |

The angles and rotation axis depend on the mesh. Only `Z` changes in this example. Two `Rotator` variables store the current rotation (`CurrentRotation`) and the target (`TargetRotate`).

![Subscribing to Ignition and choosing the target angle from Curr](./images/m7_ignition_event.png)

On **Event Blueprint Begin Play**, the animation gets the Pawn through **Try Get Pawn Owner**, subscribes to `Ignition` with **Subscribe on Input Int**, and enables updates. When the input changes, `OnReceive` receives the vehicle (`Vehicle`), previous value (`Prev`), and new value (`Curr`).

`OnReceive` turns updates back on through **Set Enable**. **Switch on Int** uses `Curr` to select the angle and updates `TargetRotate`. For example, when the input changes from `2` to `1`, the key returns from 90° to 60°.

**VehicleLib** · [Ignition switch controller (IgnitionKeyProcessor)](../VehicleLib_MD/05_Components_Chassis_and_Subsystems.md#25-ignitionkeyprocessor--ignition-switch-controller)

### 4.3. Smoothing the Rotation

![Updating the key rotation until the movement finishes](./images/m7_animation_update.png)

While the animation is active, **Event Blueprint Update Animation** calls `InterpolateCurrentToTargetRotate`. It moves the key toward its target using the elapsed time since the last frame (`Delta Time X`). Higher `Speed` values make the key turn faster. The example uses `Speed = 10.0`.

![InterpolateCurrentToTargetRotate and its completion check](./images/m7_rotation_interp.png)

**RInterp To** calculates the next rotation. The `Current Rotate` parameter is passed by reference, so **Set Rotator (by ref)** writes the result directly to `CurrentRotation`. When the rotations match within a tolerance of `0.001`, the function returns `Finished = True` and **Set Enable** turns updates off.

### 4.4. Rotating the Bone in the AnimGraph

![Applying CurrentRotation to Bone01](./images/m7_key_animgraph.png)

In the **AnimGraph**, **Transform (Modify) Bone** applies `CurrentRotation` to `Bone01`. With `Alpha = 1.0`, the full rotation takes effect. **Local To Component** and **Component To Local** convert the pose to component space and back.

### 4.5. Pausing Updates While Idle

![SetEnable controls animation playback and component updates](./images/m7_key_enable.png)

`SetEnable` gets the key component through **Get Owning Component**. When `Enable = True`, it resumes animation and enables the component’s **Tick**. When `Enable = False`, **Pause Anims** becomes `True` and **Set Component Tick Enabled** stops per-frame updates on that component. The `Ignition` subscription stays active.

> [!TIP]
> Test the sequence `0 → 1 → 2 → 1 → 0` in the game. The key should move smoothly through `0° → 60° → 90° → 60° → 0°` and respond again after a pause. You can use the same approach for steering column switches, buttons, and levers.

---

Open **[Module 8. Vehicle Interface Reference](./08_Vehicle_Interfaces.md)** for the functions, event parameters, and structure fields of both interfaces.
