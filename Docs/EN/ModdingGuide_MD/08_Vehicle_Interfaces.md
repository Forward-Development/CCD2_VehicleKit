# Module 8. Vehicle Interface Reference

**Navigation:** [README](./README.md) | [01. Minimal Car](./01_Minimal_Car_QuickStart.md) | [02. Exterior, Lights & World](./02_Exterior_Lights_and_World.md) | [03. Interior, Dashboard & Cameras](./03_Interior_Dashboard_Cameras_Seats.md) | [04. Mirrors & Wipers](./04_Mirrors_and_Wipers.md) | [05. Sounds & FMOD](./05_Sounds_and_FMOD.md) | [06. Specifications & Physics Tuning](./06_Advanced_Specs_Logic_and_Reference.md) | [07. Custom Blueprint Logic](./07_Custom_Blueprint_Logic.md) | **08. Vehicle Interface Reference** | [09. Localization](./09_Localization.md) | [10. Cheat Sheet & Final Checklist](./10_Cheat_Sheet_and_Final_Checklist.md)

---

Both interfaces are available on the player’s vehicle Pawn. [Module 7](./07_Custom_Blueprint_Logic.md) shows how to get the Pawn from a component and handle changes to `Ignition`.

**[1. VehicleInterface Reference](#1-vehicleinterface-reference)** — vehicle access, physics initialization, and attached vehicles.

**[2. VehiclePhysicsInterface Reference](#2-vehiclephysicsinterface-reference)** — vehicle details, wheels, physics channels, states, and collisions.

---

## 1. VehicleInterface Reference

The tables use Blueprint node names. In `VehicleInterface.h`, `UVehicleInterface` declares the interface and `IVehicleInterface` declares the functions.

- [1.1. Vehicle Access](#11-vehicle-access)
- [1.2. Physics Initialization](#12-physics-initialization)
- [1.3. Attached Vehicles](#13-attached-vehicles)

### 1.1. Vehicle Access

| Function | Parameters | Result | Description |
| --- | --- | --- | --- |
| `Get Actor` | — | `Actor` | Returns the vehicle Actor. |
| `Get Root Mesh` | — | `Mesh Component` | Returns the vehicle’s root mesh. |
| `Get Transform` | — | `Transform` | Returns the vehicle’s position, rotation, and scale. |
| `Get Physics` | — | `Vehicle Physics Interface` | Returns the vehicle’s physics interface. |
| `Has Valid Physics` | — | `Boolean` | Checks whether the vehicle has a valid physics model. |
| `Is Ghost` | — | `Boolean` | Checks whether the vehicle is a ghost. |

### 1.2. Physics Initialization

| Function | Parameters | Result | Description |
| --- | --- | --- | --- |
| `Subscribe on Physics Initialized` | `Event` (FOnPhysicsInitializedAction) | — | Registers a handler for physics initialization. |
| `Unsubscribe on Physics Initialized` | `Event` (FOnPhysicsInitializedAction) | — | Removes the physics initialization handler. |

If **Has Valid Physics** returns `True`, the physics interface is ready. Otherwise, you can subscribe to initialization. The `FOnPhysicsInitializedAction` delegate supplies `Physics` of type `Vehicle Physics Interface`.

### 1.3. Attached Vehicles

| Function | Parameters | Result | Description |
| --- | --- | --- | --- |
| `Get Master` | — | `Vehicle Interface` | Returns the lead vehicle. |
| `Get Attachments` | — | `Vehicle Interface[]` | Returns the array of attached vehicles. |
| `Attach` | `Attachment` (Vehicle Interface), `Config Name` (String) | — | Attaches a vehicle using the named configuration. |
| `Detach` | `Attachment` (Vehicle Interface) | — | Detaches the specified vehicle. |
| `Subscribe on Attach` | `On Attach Action` (FOnAttachSignature) | — | Subscribes to attachment events. |
| `Unsubscribe on Attach` | `On Attach Action` (FOnAttachSignature) | — | Unsubscribes from attachment events. |
| `Subscribe on Detach` | `On Attach Action` (FOnAttachSignature) | — | Subscribes to detachment events. |
| `Unsubscribe on Detach` | `On Attach Action` (FOnAttachSignature) | — | Unsubscribes from detachment events. |

> [!NOTE]
> Only the lead vehicle broadcasts these events. The `FOnAttachSignature` delegate supplies two `Vehicle Interface` references. `Master` is the lead vehicle and `Slave` is the vehicle being attached or detached.

---

## 2. VehiclePhysicsInterface Reference

`VehiclePhysicsInterface.h` declares `UVehiclePhysicsInterface`, its functions in `IVehiclePhysicsInterface`, and two data structures.

- [2.1. Simulation Status](#21-simulation-status)
- [2.2. Vehicle Details](#22-vehicle-details)
- [2.3. Physical Properties of Details](#23-physical-properties-of-details)
- [2.4. Wheels](#24-wheels)
- [2.5. Input Channels](#25-input-channels)
- [2.6. Input Change Events](#26-input-change-events)
- [2.7. Output Channels](#27-output-channels)
- [2.8. Component States](#28-component-states)
- [2.9. Vehicle Collisions](#29-vehicle-collisions)

### 2.1. Simulation Status

| Function | Parameters | Result | Description |
| --- | --- | --- | --- |
| `Get Vehicle` | — | `Vehicle Interface` | Returns the vehicle that owns this physics model. |
| `Get Options` | — | `Map<String, String>` | Returns the option names and values used to create the physics model. |
| `Is Simulation Started` | — | `Boolean` | Checks whether the simulation has started. |
| `Is Frozen` | — | `Boolean` | Checks whether the simulation is frozen. |

**VehicleLib** · [Configurations and options.xml](../VehicleLib_MD/01_Architecture_and_Config.md#22-the-optionsxml-trim-system-and-section-overrides-in-vehicleini)

### 2.2. Vehicle Details

| Function | Parameters | Result | Description |
| --- | --- | --- | --- |
| `Get Detail Count` | — | `Integer` | Number of vehicle details. |
| `Get Detail Index` | `Detail Name` (Name) | `Integer` | Looks up a detail by name. Returns `-1` if the name is missing. |
| `Get Detail Name` | `Detail Index` (Integer) | `Name` | Returns the detail name for an index. |
| `Get Root Detail Index` | — | `Integer` | Index of the root physical detail. |
| `Is Detail Physical` | `Detail Index` (Integer) | `Boolean` | Checks whether the detail has a physical representation. |
| `Get Detail Transform` | `Detail Index` (Integer) | `Transform` | World transform of the detail. |
| `Get Detail Local Bounds` | `Detail Index` (Integer) | `Box Sphere Bounds` | Bounds of the detail in local space. |
| `Get Detail Mesh` | `Detail Index` (Integer) | `Mesh Component` | Mesh component bound to the detail. |

> [!TIP]
> If you access the same detail repeatedly, look it up once with **Get Detail Index** and store the index. Check that the result differs from `-1` before using it.

### 2.3. Physical Properties of Details

These functions apply to physical details. Check the index with **Is Detail Physical**. Both `Detail` and `Detail Index` take a detail index.

| Function | Parameters | Result | Description |
| --- | --- | --- | --- |
| `Get Detail Mass` | `Detail Index` (Integer) | `Double` | Mass in kilograms. |
| `Get Detail Com` | `Detail Index` (Integer) | `Vector` | World position of the center of mass. |
| `Get Detail Com Offset` | `Detail Index` (Integer) | `Vector` | Local center of mass offset. |
| `Set Detail Com Offset` | `Offset` (Vector), `Detail Index` (Integer) | — | Sets the local center of mass offset. |
| `Get Detail Linear Velocity` | `Detail Index` (Integer) | `Vector` | World-space linear velocity of the center of mass in cm/s. |
| `Set Detail Linear Velocity` | `Velocity` (Vector), `Detail` (Integer) | — | Sets the world-space linear velocity of the center of mass in cm/s. |
| `Get Detail Angular Velocity` | `Detail Index` (Integer) | `Vector` | World-space angular velocity about the center of mass in rad/s. |
| `Set Detail Angular Velocity` | `Velocity` (Vector), `Detail` (Integer) | — | Sets the world-space angular velocity in rad/s. |

> [!NOTE]
> **Get Detail Linear Velocity** returns a vector in cm/s. The `Speed` output reports vehicle speed in m/s.

### 2.4. Wheels

| Function | Parameters | Result | Description |
| --- | --- | --- | --- |
| `Get Wheel Count` | — | `Integer` | Number of wheels. |
| `Get Wheel Contact` | `Wheel Index` (Integer) | `Wheel Contact` | Wheel contact data. |
| `Get Wheel Transform` | `Wheel Index` (Integer) | `Transform` | World transform of the wheel in Unreal Engine coordinates. |
| `Get Wheel Radius` | `Wheel Index` (Integer) | `Double` | Wheel radius. |
| `Get Wheel Width` | `Wheel Index` (Integer) | `Double` | Wheel width. |
| `Get Wheel Detail Index` | `Wheel Index` (Integer) | `Integer` | Index of the detail bound to the wheel. |

**VehicleLib** · [Suspension and steering](../VehicleLib_MD/05_Components_Chassis_and_Subsystems.md#1-suspension-and-steering)

#### Wheel Contact Structure (`FWheelContact`)

Use **Break Wheel Contact** or **Split Struct Pin** to inspect the result of **Get Wheel Contact**.

| Field | Type | Description |
| --- | --- | --- |
| `Has Contact` | `Boolean` | Whether the wheel is touching a surface. |
| `Position` | `Vector` | Contact point position. |
| `Rotation` | `Rotator` | Contact plane orientation. `X` points forward and `Z` points up along the suspension. |
| `Material` | `Physical Material` | Physical material of the surface. |
| `Force` | `Vector` | Force the wheel applies to the suspension in wheel-local coordinates. |
| `Torque` | `Vector` | Torque the wheel applies to the suspension in wheel-local coordinates. |
| `Slip Velocity` | `Vector` | Slip velocity. `X` is longitudinal, `Y` is lateral, and `Z = 0`. |
| `Burnout Power` | `Vector` | Slip vector in the contact plane. Its magnitude is the energy released per second. |
| `Contact Patch Area` | `Double` | Current contact patch area. |

> [!TIP]
> Check `Has Contact` first. Use `Material` and `Slip Velocity` to choose an effect for the road surface and amount of slip.

### 2.5. Input Channels

| Function | Parameters | Result | Description |
| --- | --- | --- | --- |
| `Get Input Bool` | `Name` (String) | `Boolean` | Reads a Boolean input. |
| `Get Input Int` | `Name` (String) | `Integer` | Reads an Integer input. |
| `Get Input Double` | `Name` (String) | `Double` | Reads a Real input. |
| `Set Input Bool` | `Name` (String), `Input` (Boolean) | — | Sets a Boolean input. |
| `Set Input Int` | `Name` (String), `Input` (Integer) | — | Sets an Integer input. |
| `Set Input Double` | `Name` (String), `Input` (Double) | — | Sets a Real input. |
| `Has Input` | `Name` (String) | `Boolean` | Checks for a channel of any type. |
| `Has Input Bool` | `Name` (String) | `Boolean` | Checks for a Boolean input. |
| `Has Input Int` | `Name` (String) | `Boolean` | Checks for an Integer input. |
| `Has Input Double` | `Name` (String) | `Boolean` | Checks for a Real input. |

| Function | Name | Value |
| --- | --- | --- |
| `Get Input Int` | `Ignition` | Ignition key position |
| `Get Input Double` | `Accelerator` | Accelerator pedal position |
| `Get Input Double` | `Brake` | Brake pedal position |
| `Get Input Double` | `Steering` | Steering input |

**VehicleLib** · [Input channels](../VehicleLib_MD/02_Named_IO_and_States.md#21-input-channels-inputelements-and-inputprocessors--one-input-per-row)

### 2.6. Input Change Events

| Function | Parameters | Result | Description |
| --- | --- | --- | --- |
| `Subscribe on Input Bool` | `Name` (String), `Event` (FOnInputBoolChange) | — | Subscribes to changes in a Boolean input. |
| `Subscribe on Input Int` | `Name` (String), `Event` (FOnInputIntChange) | — | Subscribes to changes in an Integer input. |
| `Subscribe on Input Double` | `Name` (String), `Event` (FOnInputDoubleChange) | — | Subscribes to changes in a Real input. |
| `Unsubscribe on Input Bool` | `Name` (String), `Event` (FOnInputBoolChange) | — | Unsubscribes from a Boolean input. |
| `Unsubscribe on Input Int` | `Name` (String), `Event` (FOnInputIntChange) | — | Unsubscribes from an Integer input. |
| `Unsubscribe on Input Double` | `Name` (String), `Event` (FOnInputDoubleChange) | — | Unsubscribes from a Real input. |

Each handler receives `Vehicle` of type `Vehicle Interface`, the previous value `Prev`, and the new value `Curr`. The delegate determines the type of both values. To unsubscribe, pass the same channel name and event handler.

| Delegate | Prev / Curr |
| --- | --- |
| `FOnInputBoolChange` | `Boolean` |
| `FOnInputIntChange` | `Integer` |
| `FOnInputDoubleChange` | `Double` |

### 2.7. Output Channels

| Function | Parameters | Result | Description |
| --- | --- | --- | --- |
| `Get Output Bool` | `Name` (String) | `Boolean` | Reads a Boolean output. |
| `Get Output Int` | `Name` (String) | `Integer` | Reads an Integer output. |
| `Get Output Double` | `Name` (String) | `Double` | Reads a Real output. |
| `Has Output` | `Name` (String) | `Boolean` | Checks for a channel of any type. |
| `Has Output Bool` | `Name` (String) | `Boolean` | Checks for a Boolean output. |
| `Has Output Int` | `Name` (String) | `Boolean` | Checks for an Integer output. |
| `Has Output Double` | `Name` (String) | `Boolean` | Checks for a Real output. |

| Function | Name | Value |
| --- | --- | --- |
| `Get Output Double` | `Speed` | Vehicle speed in m/s |
| `Get Output Double` | `RPM` | Engine speed in rpm |
| `Get Output Double` | `Voltage` | Ignition circuit voltage in volts |

> [!NOTE]
> Multiply `Speed` by `3.6` to get km/h. Reading outputs from attached vehicles is currently unsupported.

**VehicleLib** · [Output channels](../VehicleLib_MD/02_Named_IO_and_States.md#23-output-channels-outputelements--one-output-per-row)

### 2.8. Component States

The XML `<StateElements>` section defines the available states. Supply the state name in `Name` and the new value in `State`.

| Function | Parameters | Result | Description |
| --- | --- | --- | --- |
| `Set State Bool` | `Name` (String), `State` (Boolean) | — | Sets a Boolean state. |
| `Set State Int` | `Name` (String), `State` (Integer) | — | Sets an Integer state. |
| `Set State Double` | `Name` (String), `State` (Double) | — | Sets a Real state. |

**VehicleLib** · [States](../VehicleLib_MD/02_Named_IO_and_States.md#22-state-channels-stateelements--one-state-per-row)

### 2.9. Vehicle Collisions

| Function | Parameters | Result | Description |
| --- | --- | --- | --- |
| `Get Collisions` | — | `Collisions → Vehicle Collision Info[]` | Fills the `Collisions` output array with current collisions. |
| `Subscribe on Collision` | `Event` (FOnVehicleCollision) | — | Subscribes to vehicle collision events. |
| `Unsubscribe on Collision` | `Event` (FOnVehicleCollision) | — | Unsubscribes from vehicle collision events. |

The `FOnVehicleCollision` delegate supplies `Vehicle` of type `Vehicle Interface` and `Info` of type `Vehicle Collision Info`.

#### Vehicle Collision Info Structure (`FVehicleCollisionInfo`)

| Field | Type | Description |
| --- | --- | --- |
| `Location` | `Vector` | Contact point in world coordinates. |
| `Normal` | `Vector` | Surface normal at the contact point. |
| `Accumulated Impulse` | `Vector` | Accumulated impulse including normal and friction impulses. |
| `Contact Delta Velocity` | `Vector` | Velocity difference between the points in contact. |
| `Penetration Depth` | `Double` | Penetration depth at contact. |
| `Self Component` | `Primitive Component` | Vehicle component involved in the impact. |
| `Other Component` | `Primitive Component` | Component the vehicle collided with. |

> [!TIP]
> Use `Location` to place an impact effect and `Normal` to orient it. `Self Component` identifies the part of the vehicle involved in the collision.

---

Continue to **[Module 9. Vehicle Localization](./09_Localization.md)** to translate the vehicle name and specifications on the selection card.
