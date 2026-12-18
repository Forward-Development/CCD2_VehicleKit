# Module 4. Mirrors & Wipers

**Navigation:** [README](./README.md) | [01. Minimal Car](./01_Minimal_Car_QuickStart.md) | [02. Exterior, Lights & World](./02_Exterior_Lights_and_World.md) | [03. Interior, Dashboard & Cameras](./03_Interior_Dashboard_Cameras_Seats.md) | **04. Mirrors & Wipers** | [05. Sounds & FMOD](./05_Sounds_and_FMOD.md) | [06. Specifications & Physics Tuning](./06_Advanced_Specs_Logic_and_Reference.md) | [07. Custom Blueprint Logic](./07_Custom_Blueprint_Logic.md) | [08. Vehicle Interface Reference](./08_Vehicle_Interfaces.md) | [09. Localization](./09_Localization.md) | [10. Cheat Sheet & Final Checklist](./10_Cheat_Sheet_and_Final_Checklist.md)

---

In this module, you will configure three key driving-simulator features:
1. **Rear-view mirrors** (left, right, and interior center) — rendered live via dedicated capture cameras.
2. **Windshield wipers** (front and optional rear) — driven by skeletal animation and erasing raindrops from the glass.
3. **Windows with raindrops (`Window`)** — windshield, rear, and side glass with raindrop simulation and wiper wiping.

---

## 1. Rear-View Mirrors (`Mirror`)

Mirror reflections in City Car Driving 2.0 are powered by render cameras bound to separate reflective surface meshes.

### 1.1. Preparing & Importing Mirror Meshes
![3D mirror reflective surface orientation (+Z up/normal, +Y down)](./images/m4_mirror_3d_axes.png)

1. Export a **separate mesh for each mirror** (left, right, center) — containing only the reflective glass surface (keep the mirror housing on the body/interior).
2. **Strict axis orientation:**
   - **`+Z` axis** defines the reflective face normal (pointing straight up along `+Z`, with the mirror surface lying in the `XY` plane!).
   - **`+Y` axis** points **downward** along the mirror glass.
   *(This alignment is required by the UV generation script, which projects vertex `X` and `Y` coordinates.)*
3. **Import into UE:** same as wheels — **`Import Collisions` = OFF**, **`Fallback Collision Type` = OFF (`None`)**, **`Import Materials` = OFF**, **`Build Nanite` = OFF**.
4. **Material:** you **can leave the material slot empty** — the game automatically applies a dynamic reflection material. To [preview reflections in the editor](#14-previewing-mirror-reflections-in-the-editor), use the materials in **Section 1.4**. *(`MI_Mod_Mirror` is only for the center mirror housing.)*

### 1.2. Adding the `Camera` Socket & Generating UVs in UE

Repeat these 2 steps for **every** mirror Static Mesh:

#### Step 1. Add the `Camera` Socket
1. Double-click the mirror Static Mesh to open it.
2. Open **Window → Socket Manager** and click **`+`** (Create Socket).
3. Rename the socket strictly to **`Camera`**.
4. Adjust the socket's **`Relative Rotation`** as needed — this rotation determines where the mirror capture camera looks.
5. Click **Save** and close the mesh editor.

![Camera socket setup and generated UVs across all 3 mirrors](./images/m4_mirror_socket_uv.png)

#### Step 2. Run the UV Generation Script (`Generate UVs by Vertex Positions`)
1. In the **Content Browser**, right-click the mirror Static Mesh asset.
2. Choose:
   **`Scripted Asset Actions → UV → Generate UVs by Vertex Positions`**
3. The script automatically generates UVs from vertex positions on **UV channel 1**, stores mirror bounds in asset metadata, and enables `Allow CPU Access`.
4. **Be sure to Save the asset** (`Ctrl + S` or **RMB → Save**) so the `*` icon disappears!

![Running Scripted Asset Actions → UV → Generate UVs by Vertex Positions](./images/m4_mirror_script_menu.png)

### 1.3. Attaching Mirrors in Actor `V_<ModName>`
1. Add a `StaticMeshComponent` for each mirror (e.g., under `Body` for side mirrors and `InteriorObjects` for the center mirror), with **`NoCollision`** and **`Receives Decals = False`**.
2. Position and rotate each mirror into its housing on the car.
3. On each mirror component, add `Asset User Data → Control Asset Data` → **`ControlBlock`** named **`Mirror`**:
   - *(Optional)* Add property **`FOV`** of type **`Control Property Float`** (mirror camera field of view in degrees).
   - **Recommended `FOV` range: `20–40`** (higher values hurt performance and distort distance perception).
4. Click **Compile** and **Save**.

### 1.4. Previewing Mirror Reflections in the Editor

*(Optional)* To adjust the camera direction and field of view (`FOV`) without launching the game, display the camera feed directly on the reflective surface of the mirror.

The **`Content/ModdingHelpers/Mirrors/`** folder contains a texture (**`Render Target`**) and a material for each mirror. The camera writes the image to the texture, and the material displays it on the mirror mesh.

![Materials and render targets for all three mirrors in ModdingHelpers/Mirrors](./images/m4_mirror_editor_assets.png)

| Mirror | Camera texture (`Texture Target`) | Mirror material |
| --- | --- | --- |
| Left | `RT_EdLeftMirror` | `MM_EdLeftMirror` |
| Right | `RT_EdRightMirror` | `MM_EdRightMirror` |
| Center (interior) | `RT_EdCentralMirror` | `MM_EdCentralMirror` |

Repeat the following steps for **each** mirror. The screenshots show the center mirror.

#### Step 1. Add a Capture Camera

1. Open the `V_<ModName>` Actor. In the **Components** tree, select the `StaticMeshComponent` for the reflective surface of the mirror.
2. Click **`+ Add → Scene Capture Component 2D`**. Make sure the camera is a child of the mirror mesh component.
3. Give the camera a descriptive name, such as `Ed_CameraC` for the center mirror, `Ed_CameraL` for the left mirror, or `Ed_CameraR` for the right mirror.

![Ed_CameraC under the center mirror mesh in the Components tree](./images/m4_mirror_editor_camera_hierarchy.png)

#### Step 2. Attach the Camera to the Socket and Configure the Capture

1. Select the camera. Under **Details → Sockets → Parent Socket**, choose the **`Camera`** socket you created in **Section 1.2**.
2. Set the camera's relative location and rotation to zero so it matches the socket's position and orientation.

![Selecting the Camera socket in Parent Socket](./images/m4_mirror_editor_camera_socket.png)

In the same camera's **Details** panel, configure the capture settings.

- **`Projection → Field of View`** — match the **`FOV`** property of the **`Mirror`** block on the mirror mesh. If you haven't added `FOV` yet, follow **Section 1.3**. The example uses **`35`** degrees for both settings.
- **`Scene Capture → Texture Target`** — choose the render target for this mirror from the table above.

![A 35° field of view and RT_EdCentralMirror for the center mirror](./images/m4_mirror_editor_camera_settings.png)

- **`Scene Capture → Capture Source`** — select **`BaseColor in RGB (Deferred Renderer only)`**.
- Leave **`Capture Every Frame`** and **`Capture on Movement`** enabled so the preview updates as you make adjustments.

![BaseColor in RGB selected as the Capture Source with both capture options enabled](./images/m4_mirror_editor_capture_source.png)

#### Step 3. Exclude the Preview Camera from the Game

Select the `Scene Capture Component 2D` preview camera in the **Components** tree. Choose one of these two options to exclude it from the game.

- Enable **`Details → Cooking → Is Editor Only`**. UE excludes the camera when packaging the mod.
- Under `Asset User Data → Control Asset Data`, add a **`ControlBlock`** named **`Ignore`**. Leave **`Properties`** empty.

Check that the preview camera name turns **red** in the **Components** tree.

![Ignore block on the mirror preview camera](./images/m1_controlblock_ignore.png)

> [!IMPORTANT]
> Exclude **only the preview camera**. Keep the **`Mirror`** block on the mirror mesh and make sure **`Is Editor Only`** is off on the mesh.

#### Step 4. Assign the Material and Check the Reflection

1. In the **Components** tree, select the `StaticMeshComponent` for the reflective surface of the mirror.
2. Under **Details → Materials → Element 0**, assign the material from the same row of the table as your render target. For example, pair `RT_EdCentralMirror` with **`MM_EdCentralMirror`**.
3. Click **Compile** and **Save**.

![MM_EdCentralMirror assigned to Element 0 on the center mirror](./images/m4_mirror_editor_material.png)

Place the vehicle Actor in the level and check the reflection. To change the viewing direction, open the mirror `Static Mesh`, adjust the **`Relative Rotation`** of the **`Camera`** socket, and save the mesh.

> [!TIP]
> If you change **`Field of View`** on the preview camera, copy the new value to **`FOV`** in the **`Mirror`** block. The game uses this value.
>
> For a complete example of all three mirrors, open `Plugins/Mods Content/CieBensVGruppe/V_CieBensVGruppe`.

---

## 2. Windshield Wipers (`Wippers`)

Wipers in City Car Driving 2.0 are driven by **skeletal animation**.

### 2.1. Preparing the 3D Model & Animation
![Sample wiper Skeletal Mesh and bone hierarchy](./images/m4_wipers_skeleton.png)

> [!IMPORTANT]
> In your 3D editor, create a single skeleton (Armature) for both front wipers with **one shared root bone**. Make the first bone of each wiper a direct child of the root bone.
>
> ```text
> Root bone
> ├── First bone of the left wiper
> └── First bone of the right wiper
> ```
>
> Without a shared root bone, UE may import the bones of only one wiper into the skeleton.

1. Skin the wiper arms and blades to the skeleton and animate the sweep motion.
2. **Important about the animation cycle:** your `Animation Sequence` must contain **only the first half of the cycle** — sweeping from the resting (bottom) position to the extreme (top) position! The game plays the return stroke automatically.

![Wiper animation sequence: frame 0% (rest) to frame 100% (top extreme)](./images/m4_wipers_animation_cycle.png)

3. If your vehicle has both front and rear wipers, export them as **two separate Skeletal Meshes** (front wipers together in one mesh, rear wiper in another).

### 2.2. Importing & Assigning Material
1. Import the wiper `.fbx` into `MyFirstCar/Meshes/`. In the import dialog:
   - Enable **`Skeletal Mesh`** and **`Import Animations`**.
   - Disable **`Import Collisions`** / **`Fallback Collision Type`** / Physics Asset creation if not needed, and uncheck **`Import Materials`**.
   - This creates a `Skeletal Mesh`, `Skeleton`, and `Animation Sequence`.
2. Create a Material Instance from **`MI_Mod_Wipers`** (`Content/Common/MasterMaterials/VehicleMaterials/ModMaterials/MI_Mod_Wipers`) and assign it to the `Skeletal Mesh`.

### 2.3. Setting Up Wiping-Zone Sockets (for Raindrop Wiping)
To enable wipers to erase raindrops from the windshield or rear window, add two sockets per wiper blade on the **wiper skeleton** marking the upper and lower tips of the rubber blade:
1. Double-click your wiper `Skeletal Mesh` (or `Skeleton`).
2. In the **Skeleton Tree**, right-click the moving blade bone → **Add Socket** and create a pair of sockets for the upper and lower ends of the blade (e.g., `LeftUpper` and `LeftBottom`, `RightUpper` and `RightBottom` for front wipers; `Upper` and `Bottom` for the rear wiper — see `SM_CieBensVGruppe_Wipers` and `SM_CieBensVGruppe_RearWipers` as a working reference).
3. Position the sockets right at the tips of the rubber blade close to the glass and scrub the animation to verify both sockets sweep smoothly along the glass.
   - *Tip:* if a bone was imported with a non-unit scale (e.g., `100`), rely on the visual position in the `Skeletal Mesh` viewport — socket `Relative Location` offsets are scaled by the bone scale.
4. Click **Save**.

### 2.4. Attaching Wipers in Actor `V_<ModName>`

> [!WARNING]
> **Watch the exact `ControlBlock` spelling:**
> In the game code, this block is spelled **`Wippers`** — **with two `p`s**! Writing `Wipers` will cause wipers not to work.

1. Open `V_<ModName>` and add a **`Skeletal Mesh`** component (`+ Add → Skeletal Mesh`) with **`NoCollision`** and **`Receives Decals = False`**.
2. Position it on the windshield (or rear window).
3. In **Details**, configure:
   - **Mesh → Skeletal Mesh Asset:** select your imported wiper `Skeletal Mesh`.
   - **Animation → Animation Mode:** select **`Use Animation Asset`**.
   - **Animation → Anim to Play:** select your `Animation Sequence` (first half of the sweep).
4. Add `Asset User Data → Control Asset Data` → **`ControlBlock`** named **`Wippers`**:
   - Add property **`Side`** of type **`Control Property String`**:
     - **`Front`** — for front wipers;
     - **`Rear`** — for the rear wiper.
   - *(For raindrop wiping)* Add property **`WiperSockets`** of type **`Control Property String Array`** listing socket pairs in **`<UpperSocket>:<BottomSocket>`** format:
     - Example for front wipers (2 blades): `LeftUpper:LeftBottom`, `RightUpper:RightBottom`.
     - Example for rear wiper (1 blade): `Upper:Bottom`.
     - *(Without `WiperSockets`, wipers still animate visually but will not erase raindrops from the glass.)*
5. Make sure `FrontWindshieldWiper_Resistance > 0` (and `BackWindshieldWiper_Resistance > 0` if you have a rear wiper) is set in `[CarElectrics]` inside `Vehicle.ini`.
6. Click **Compile** and **Save**.

---

## 3. Windows with Raindrops (`Window`)

In City Car Driving 2.0, raindrops and wiper trails are rendered on dedicated window meshes using a Niagara simulation and dynamic glass material.

### 3.1. Preparing & Importing Window Meshes
1. For **each** window (windshield, rear, front/rear side windows), prepare a pair of separate meshes (as in `CieBensVGruppe` — `SM_CieBensVGruppe_Windshield*_Inner` and `*_Outter`):
   - **`Inner`** — interior glass layer (runs raindrop simulation and wiper wiping; visible from inside the cabin).
   - **`Outter`** — exterior glass layer (exterior glass appearance and reflections; does not run raindrops and needs no `ControlBlock`).
2. **Strict local axis orientation for `Inner` meshes** (same as mirrors):
   - The glass mesh must lie in the local **`XY`** plane with **`+Z` pointing outward** (glass normal).
   - Tilt/placement on the car body is controlled via component transform in `V_<ModName>`, not baked into the mesh's local rotation.
3. **Import & material in UE:**
   - On import, set **`Import Collisions = False`**, **`Fallback Collision Type = None`**, **`Build Nanite = False`**, and disable **`Import Materials`**.
   - Assign a `Material Instance` inheriting from **`MI_Mod_Glass`** (`Content/Common/MasterMaterials/VehicleMaterials/ModMaterials/MI_Mod_Glass`) — in-game, `MI_Mod_Glass` already inherits from the `M_CarWindowGlass` raindrop shader, so your tint, color (`BaseColor`, `ThinColor`), `Rough`, and `Specular_int` settings are preserved. *(If slot 0 is left empty, the game assigns the base `MI_Mod_Glass` as a fallback.)*

### 3.2. Generating UVs in UE (`Generate UVs by Vertex Positions`)
Run this action on **every** interior window `StaticMesh` (**`Inner`**):
1. In the **Content Browser**, select your interior window mesh assets (`*_Inner`) and **Right-Click**.
2. Choose:
   **`Scripted Asset Actions → UV → Generate UVs by Vertex Positions`**
3. The script automatically:
   - generates planar **UV channel 1** from local vertex `XY` positions;
   - writes mesh bounds (`MinBound` / `MaxBound`) into `AssetMeshBoundData`;
   - enables **`Allow CPU Access`**;
   - disables automatic Lightmap UV generation on UV channel 1 (`Generate Lightmap UVs = False`, `LightMapCoordinateIndex = 0`) so UE does not overwrite UV1 during mesh build.
4. Check the Output Log for any warnings about Nanite or `Z`-axis extent, and **be sure to save all window meshes** (`Ctrl + Shift + S`).

### 3.3. Attaching Windows in Actor `V_<ModName>`
1. Add a `StaticMeshComponent` for each window's outer (`Outter`) and inner (`Inner`) glass with **`NoCollision`**, **`Receives Decals = False`**, and **`Scale = (1.0, 1.0, 1.0)`**.
2. Place the windows on the vehicle body (attaching `Inner` as a child of `Outter` with a slight inward `Z` offset works cleanly, as in `V_CieBensVGruppe`).
3. On **each interior (`Inner`)** window component, add `Asset User Data → Control Asset Data` → **`ControlBlock`** named **`Window`** *(outer `Outter` windows do not need a `Window` block)*:

| Property | Type | Required | Description |
| --- | --- | :-: | --- |
| **`WiperSide`** | `Control Property String` | Optional | **`Front`** — binds the window to front wipers; **`Rear`** — binds to the rear wiper. If omitted, creates a standard side window without wipers. |
| **`DropsPixelsPerCm`** | `Control Property Int` | Optional | Raindrop render-target resolution in pixels per centimeter (`1..100`). Defaults to **`10`** for `WiperSide = Front` and **`8`** for all other windows. |

   *(For a standard side window, an empty `Window` block with no properties is enough — the game automatically tags it `WindowInner` and attaches the raindrop simulation.)*

4. Click **Compile** and **Save**.

> [!TIP]
> **In-Game Reference:**
> You can inspect a complete working setup of window meshes, `AssetMeshBoundData`, wiper sockets, and `WiperSockets` in `Plugins/Mods Content/CieBensVGruppe/V_CieBensVGruppe`. For raindrop audio on the windshield and roof, configure `SoundEvent` with `RainWindow` and `RainRoof` in Module 5.

---

**Next step:** continue to **[Module 5. Vehicle Sounds & FMOD Studio](./05_Sounds_and_FMOD.md)** to customize your car's audio.
