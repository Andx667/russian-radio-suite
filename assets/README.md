# Source assets

Blender sources for the radios. These files are not packed into the mod; `tools/build_models.py` builds the P3Ds, PAAs and rvmats in `addons/<component>/data/` from them (see the script's docstring and M3TR Radio Suite's `assets/README.md`, whose pipeline this is).

## Credits

All models come from Sketchfab and must be credited wherever the mod is published.

| Model | Original | Author | Licence |
| --- | --- | --- | --- |
| R-187P1 | [R-187P1 Azart - Handheald Combat Radio](https://sketchfab.com/3d-models/r-187p1-azart-handheald-combat-radio-70225bd7152645f689593ac423bbbf6b) | Unreal Nick | [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) |
| R-159 | [R_159_Russian military radio station](https://sketchfab.com/3d-models/r-159-russian-military-radio-station-4c944f9a930440ad8ce1c95d59f6499e) | stas_rost | [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) |
| Military Radio | [Military Radio](https://sketchfab.com/3d-models/military-radio-f5c8f0420f054b32a2e977fbcd248d84) | curichenkow | CC Attribution |

## Layout

```text
assets/
  textures/   textures from the downloads, unchanged (glTF baseColor, metallicRoughness,
              emissive; names as in the download)
  entities/   one .blend per entity; materials link ../textures relatively, nothing is packed
```

Both folders are stored with Git LFS (`git lfs install` before cloning).

## Conventions

- Real-world scale in metres, object scale applied.
- Origin at the bottom centre of the entity, resting on Z = 0.
- Front faces **+Y**, Arma's forward axis with Arma 3 Object Builder.
- Each entity file has one collection named `rusr_<entity>`, holding an empty `rusr_<entity>` that all parts are parented to.

## Entities

| File | What it is | Parts | Faces | Size W×D×H (m) |
| --- | --- | --- | --- | --- |
| `r187p1.blend` | R-187P1 handheld with its stub antenna | 6 | 5,854 | 0.071 × 0.035 × 0.267 |

### R-187P1

Imported through Blender's Sketchfab integration; the download came at an arbitrary scale and was sized so the body is about 72 mm wide (the real set's width, approximate; check against reference). The parts are the download's meshes, one per material, named after what they are:

| Part | Source material | Faces | Textures |
| --- | --- | --- | --- |
| `body` | `lambert5` | 2,035 | baseColor, metallicRoughness (2048²) |
| `keypad` | `phongE3` | 1,404 | baseColor (2048²) |
| `display` | `phong3` | 2 | baseColor, emissive (2048²) |
| `connector` | `phongE5` | 1,111 | baseColor (2048²) |
| `antenna` | `phongE4` | 600 | none, near-black |
| `knob` | `phongE6` | 702 | none, black |

Changes from the download:

- `connector` (the gold antenna socket, about 1 cm across) decimated from 11,118 to 1,111 faces; it held 70% of the model's faces.
- The FBX hierarchy (empties, three extra UV maps) removed.

The download has no normal maps, and `lambert5_metallicRoughness` has the same values in roughness and metalness (both near 1), so the body comes out matte. The display's base colour already shows a lit reading; `phong3_emissive` is a plain tint and isn't used in game.

## Not imported yet

- **R-159**: the model has no textures (material colours only) and about 218k faces; it needs a low-poly version and a bake first.
- **Military Radio**: which real radio it shows, and therefore its true size, is still to be identified.
