# Module 9. Vehicle Localization

**Navigation:** [README](./README.md) | [01. Minimal Car](./01_Minimal_Car_QuickStart.md) | [02. Exterior, Lights & World](./02_Exterior_Lights_and_World.md) | [03. Interior, Dashboard & Cameras](./03_Interior_Dashboard_Cameras_Seats.md) | [04. Mirrors & Wipers](./04_Mirrors_and_Wipers.md) | [05. Sounds & FMOD](./05_Sounds_and_FMOD.md) | [06. Specifications & Physics Tuning](./06_Advanced_Specs_Logic_and_Reference.md) | [07. Custom Blueprint Logic](./07_Custom_Blueprint_Logic.md) | [08. Vehicle Interface Reference](./08_Vehicle_Interfaces.md) | **09. Localization** | [10. Cheat Sheet & Final Checklist](./10_Cheat_Sheet_and_Final_Checklist.md)

---

In this module, you'll translate the vehicle name and the specifications on its selection card. For example, if you added `Top speed` to `CustomSpecifications` in [Module 6](./06_Advanced_Specs_Logic_and_Reference.md), players who select Russian will see “Максимальная скорость”.

Create a separate **Localization Target** for each mod. Its settings tell Unreal Engine where to gather text and which languages to include.

---

## 1. Create a Localization Target

1. In the Unreal Editor main menu, open **Tools → Localization Dashboard**.
2. Under **Game Targets**, click **Add New Target**.
3. Open the new target and enter your mod folder name in the **Name** field.

![Add New Target button under Game Targets](./images/m9_game_targets.png)

> [!IMPORTANT]
> The target name must **match your mod folder name exactly**, including capitalization. If your folder is `Plugins/Mods/Content/MyFirstCar/`, enter `MyFirstCar` in **Name**.
>
> The build script `build_mod_dlc.bat` matches the localization target to the mod folder by name. After you run **Compile Text**, the next build automatically includes the `.locres` and `.locmeta` files from `Content/Localization/MyFirstCar/` in `MyFirstCar.pak`. You don’t need to copy translations manually.

---

## 2. Configure Text Gathering

The screenshot highlights the settings for the sample vehicle in red. Replace `CieBensVGruppe` with your folder name in both **Name** and **Include Path Wildcards**.

| Setting | Value for `MyFirstCar` |
| --- | --- |
| **Name** | `MyFirstCar` |
| **Loading Policy** | Select `Game` |
| **Gather from Text Files** | Uncheck |
| **Gather from Packages** | Check |
| **Gather from Packages → Include Path Wildcards → Index [0]** | Select `Project` and enter `Plugins/Mods/Content/MyFirstCar/*` |
| **Target Dependencies** | Select both `Engine` and `Editor` |

Keep the trailing `/*` so Unreal Engine gathers text from assets in your mod folder and its subfolders. Leave the other settings at their defaults.

![Target settings and folder path for the CieBensVGruppe mod](./images/m9_target_settings.png)

---

## 3. Add Supported Languages

**City Car Driving 2.0** supports four languages by default. Under **Languages**, click **Add New Language** to add any missing languages one at a time.

| Language | Code |
| --- | --- |
| **English** | `en` |
| **French** | `fr` |
| **German** | `de` |
| **Russian** | `ru` |

Select **English** in the **Native** column. This is the source language, so write the original text in your mod assets in English.

![Languages after translation with English selected as Native](./images/m9_languages.png)

---

## 4. Gather and Translate Text

### 4.1. Gather Text

In Unreal Editor, click **Save All** (`Ctrl + Shift + S`). Under **Languages**, click **Gather Text** and wait for **Word Count** to update.

![Gather Text is the leftmost button on the Languages toolbar](./images/m9_gather_text.svg)

### 4.2. Translate Text

Find the **Russian** row. Under **Actions**, hover over the **leftmost button** (a sheet of paper with an arrow). Look for the tooltip **Edit translations for this culture.** Click the button to open the **Translation Editor** for Russian.

![The arrow points to the translation button in the Russian row. The inset at the top right shows the buttons in that row up close](./images/m9_edit_translations.svg)

1. In the **Translation Editor**, open the **Untranslated** tab.
2. Find the original text under **Source**. Double-click the empty **Translation** cell in the same row and enter your translation.
3. Translate the remaining entries and click **Save**.

![French (fr) example. The red outlines mark the Untranslated tab, the Translation cell, and the Save button](./images/m9_translation_editor.svg)

Return to **Languages**. Use the same button in the **French** row, then in the **German** row. Enter the translations and click **Save** for each language.

### 4.3. Compile Translations

Under **Languages**, check that **Word Count** shows **100%** for each language. If the percentages have not updated, click **Count Words**. Once all translations are complete, click **Compile Text**.

![All four languages show 100%. Compile Text is to the right of Count Words](./images/m9_compile_text.svg)

Build your `.pak` as described in [Module 1, Step 7](./01_Minimal_Car_QuickStart.md#step-7-building-the-pak-local-testing--steam-workshop-upload). Switch languages in the game settings and check the vehicle name and specifications on the selection card.

> [!TIP]
> After adding or editing source text, run **Gather Text** again. In the **Translation Editor**, translate new entries under **Untranslated** and check updated entries under **Needs Review**. Save your translations and click **Compile Text** before rebuilding the mod.

---

Before publishing, open **[Module 10. Cheat Sheet & Final Checklist](./10_Cheat_Sheet_and_Final_Checklist.md)** to review your vehicle settings and run through the final checklist.
