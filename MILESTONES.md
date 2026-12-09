# *HomeWorld* — Development Milestones & Technical Roadmap

> **Reference Design:** [`GAME_DESIGN_DOCUMENT.md`](./GAME_DESIGN_DOCUMENT.md)  
> **Locked Stack:** C++20 · OpenGL 4.6 Core · `GLFW` · `GLAD2` · `GLM` · `Jolt Physics` · `EnTT` · `cgltf` · `stb_image` · `miniaudio` · `Dear ImGui` · `RmlUi` (or SDF UI) · `sol2` (Lua) · `nlohmann/json` · `zstd`  
> **Scope:** Single-Player Only · Stylized 3D · 100% Open-Source Stack · Windows (CMake + `vcpkg`/`FetchContent`)

---

## Milestone Map

```mermaid
flowchart LR
    M0["M0: Engine & Hello Valley"] --> M1["M1: Periodic World & 100-Species Engine"]
    M1 --> M2["M2: Tier 0-1 Farming & Zero-Harm Fauna"]
    M2 --> M3["M3: Cross-Crafting & Modern Home (Tier 2-4)"]
    M3 --> M4["M4: Social Village, Dialogue & Hired NPCs"]
    M4 --> M5["M5: Tier 5-6 Rockets, Worlds & Custom Moons"]
    M5 --> M6["M6: Full Elements, Audio & Release Polish"]
```

---

## Milestone 0: Custom Engine Foundation & "Hello Valley"
**Goal:** Stand up the C++20 + OpenGL 4.6 + Jolt Physics engine from scratch and walk around a stylized 3D clearing with a Starter Hut placeholder.

### Technical & Engine Deliverables
- [ ] **Repository & Build System:**
  - CMake project structure (`src/engine`, `src/game`, `assets/`, `scripts/`, `tests/`) with `vcpkg` or `FetchContent` pulling all permissive open-source dependencies.
  - Precompiled/strict warning flags (`/W4` or `-Wall -Wextra`) and CTest integration.
- [ ] **Window, Timing & ECS Loop:**
  - `GLFW` window + `GLAD2` OpenGL 4.6 Core context + keyboard/mouse/gamepad input mapping.
  - Fixed-timestep simulation loop (`60 Hz` physics/AI tick) decoupled from variable render framerate, wired into `EnTT`.
- [ ] **Stylized 3D Renderer (v1):**
  - Forward/deferred stylized shader pipeline with directional sun + shadow map, rim lighting, and optional *Animal Crossing*-style **curved-horizon vertex shader**.
  - `cgltf` + `stb_image` asset loader supporting static meshes, skeletal animations, and instanced foliage rendering.
  - `Dear ImGui` debug overlay (FPS, draw calls, shader hot-reload button, camera toggles).
- [ ] **3D Physics & Character Controller (`Jolt Physics`):**
  - Heightfield/mesh terrain collider + Starter Hut & Crate static colliders.
  - Smooth 3D `Jolt::CharacterVirtual` player controller (walk, sprint, hop, slope handling) + third-person cozy diorama camera.
- [ ] **Audio Hook (`miniaudio`):**
  - Sound bank loader + ambient loop + footstep/shovel sound test.

### Exit Criteria
- Player can launch the executable, walk/jump smoothly around a 3D valley clearing containing the Starter Hut and Crate at a steady 60+ FPS, and toggle ImGui debug tools with live shader reload.

---

## Milestone 1: Periodic World Generator & 100-Species Data Engine
**Goal:** Implement the procedural non-carbon planet generator, modular 3D assembly, and mathematically verified 100-species crafting graph.

### World & Chemistry Deliverables
- [ ] **Xenobiology Periodic Wheel & Seed System:**
  - Deterministic PRNG seeded by `(ElementID, SeedString)`.
  - Launch first **2 Backbone Elements** completely: **Silicon (`Si`)** and **Sulfur (`S`)**, defining terrain palettes, fluid shaders (Silica-Gel vs. Sulfuric Broth), sky gradients, and material traits.
- [ ] **100-Slot Procedural Ecosystem Generator (`50 Flora` + `50 Fauna`):**
  - Fill 5 Botanical Niches (10 each) and 5 Behavioral Niches (10 each).
  - Assign **16 Universal Crafting Tags** (e.g., *Binder, Elastic, Conductive, Sweet, Glow, Rigid-Plate, Insulator, Solvent*) and map every species into the **4 Progression Channels** (Structural, Soft/Flexible, Fluid/Thermal, Energy/Signal).
- [ ] **Modular Procedural 3D Rig & Shader Assembly:**
  - Build initial base skeletal rigs + swappable 3D appendages (ears, petals, antennae, shells, tails) driven by element-themed material shaders (vitreous glass, matte sulfur, subsurface glow).
- [ ] **Headless Solvability Test Suite (`CTest`):**
  - Automated C++ test that generates 100 species across 50 random seeds for `Si` and `S` and verifies an unbroken, deadlock-free crafting path from **Tier 0 (Shovel + Hut)** to **Tier 6 (Rocket + Mini-Moon)**.

### Exit Criteria
- Spinning a `Silicon` or `Sulfur` seed generates a visually distinct 3D valley, populates 100 valid procedural species definitions, and passes 100% of automated crafting-graph solvability tests.

---

## Milestone 2: Tier 0 → Tier 1 Core Farming & Zero-Harm Fauna Loop
**Goal:** Playable vertical slice of the core cozy loop: starting with 1 Shovel and a Leaky Dirt Hut, growing weird plants, attracting/befriending pacifist animals, and upgrading to Tier 1.

### Gameplay Deliverables
- [ ] **Starter Loadout & Shovel Mechanics:**
  - Begin with **1× Starter Shovel** + **Leaky Dirt Hut** + **1 Storage Crate**.
  - Digging puddles/ponds, tilling soil plots, and gently transplanting wild saplings.
- [ ] **Elemental Gardening & Hybrids:**
  - Growth stages, element-appropriate care (Mist-Can / moisture / shade / vibration), and adjacent cross-pollination sprouting **Hybrid Flora**.
- [ ] **Pacifist Fauna AI (*Viva Piñata* Loop):**
  - Wild fauna roam outer micro-biomes; checking **Visit Conditions** (e.g., *"4 Brimstone Reeds + 1 Warm Puddle"*) lures them onto the farm.
  - **Resident Conversion:** Feed favorite snack or play chime -> creature puts on a bandana/tag and receives a procedural name (e.g., *Sir Fizz*).
  - Zero health bars, zero combat, zero harm; neglected creatures simply stroll happily back to the wild.
- [ ] **4 Zero-Harm Yield Mechanics:**
  - *Brush & Groom* (Gentle Groomer tool)
  - *Alchemy Belly* (Feed Flora X -> glow & wiggle dance -> pop out crafted Item Y)
  - *Joy & Music Sparks*
  - *Tinkering / Morphing* (processed treat/bath transforms subspecies color & upgrades yield)
- [ ] **Tools, *Alchemapedia* v1 & Hut Tier 1:**
  - Craft **Mist-Can**, **Gentle Groomer**, **Elemental Scanner**, and **Workbench**.
  - Stylized UI for **Alchemapedia** (100 silhouette slots, habitat hints, and recorded **Reaction Web** cards) + wild fauna thought-bubbles.
  - Upgrade **Tier 0 Leaky Dirt Hut → Tier 1 Elemental Cabin**.

### Exit Criteria
- Player can start fresh with just a shovel and hut, plant crops, attract and name 5+ unique fauna, trigger a weird *Alchemy Belly* feed-to-craft chain, log discoveries in the *Alchemapedia*, and upgrade their hut into a Tier 1 Elemental Cabin.

---

## Milestone 3: Cross-Crafting Depth & Modern Home (Tier 2 → Tier 4)
**Goal:** Build out the full weird-recipe crafting web, processing stations, tool evolution, and functional modern home appliances.

### Gameplay & Home Deliverables
- [ ] **Processing Stations:**
  - Fermentation Vat, Loom, Solar Cure Vat, Elemental Kiln, and Kitchen Stove.
- [ ] **Full Tool Evolution (Crude → Refined → Resonant → Modern):**
  - Implement **Harmonic Instrument**, **Grafting Trowel**, **Tinker-Satchel** (zero-harm bubble/basket transport), and upgraded tiers of Shovel, Mist-Can, Groomer, and Scanner.
- [ ] **Home Building & Interior Comforts (Tier 2 → Tier 4):**
  - **Tier 2 Crafty Cottage:** Multi-room expansion, glass windows, early plumbing (`Fluid-Siphon Sink`).
  - **Tier 3 Electrified Homestead:** Elemental Generator, power/pipe routing, Warm Lighting, Cold-Box Fridge, Automated Sprinklers.
  - **Tier 4 Modern Cozy Home:** Tiled Bathroom (`Shower`/`Bathtub`), Kitchen (`Oven` + working **`2-Slice Alien Toaster`**), Living Room (`Hi-Fi Record Player`, `Plush Sofa`, `Holo-Screen`).
- [ ] **Mechanical Comfort Payoffs:**
  - Showering grants *Fresh & Sparkly* stamina/fauna-approach buff; Fridge preserves perishables; Stove creates *Gourmet Weird Snacks*; Record Player invites resident fauna indoors to lounge on rugs.

### Exit Criteria
- Complete the GDD's signature **Hut-to-Toaster** progression chain on both *Silicon* and *Sulfur* seeds, with working indoor plumbing, lighting, refrigeration, and cozy living-room interactions.

---

## Milestone 4: Social World, Extensive NPC Dialogue & Hired Help
**Goal:** Bring the valley to life with the 8-NPC cast, deep reactive Lua/JSON dialogue trees, Coin + Barter economy, and physically walking hired farmhands.

### Social & Economy Deliverables
- [ ] **Lua (`sol2`) + JSON Dialogue Engine:**
  - Contextual token injection (`{PLANET_ELEMENT}`, `{WEATHER}`, `{NEW_APPLIANCE}`, `{FAUNA_NICKNAME}`).
  - Branching choices, friendship hearts, 5-chapter personal story arcs, and indoor couch-chat scenes.
- [ ] **8 Core NPCs & Village Settlement:**
  - Implement *Dr. Bram Silt, Pippa Sparkwrench, Chef Mallow, Barnaby Loam, Lyra Chime, Captain Oru, Tilly Coinpurse,* and *Kip Solis*.
  - Village Bazaar / Shipping Post + Guest Pods unlocked by **Home Comfort Score**.
- [ ] **Economy & Hired NPC Farmhands:**
  - **Planetary Coins** + **Trade/Barter Contracts** (e.g., *"2 Glow-Jams + 1 Elastic Cushion for 1 week of tending"*).
  - Autonomous NPC chore AI (navmesh/steering around fences and ponds, chatting with animals, taking porch tea breaks): *Garden Tender, Critter Sitter, Splicer Apprentice, Homestead Carpenter, Expedition Scout, Harmony Attendant,* and *Launch Engineer*.

### Exit Criteria
- All 8 NPCs have multi-chapter branching dialogue that reacts to your planet and named critters; players can earn Coins or cook Gourmet Snacks to hire NPCs who visibly walk the farm and complete daily chores.

---

## Milestone 5: Endgame Spacefaring — Rockets, Planets & Craftable Moons
**Goal:** Implement Tier 5–6 progression, backyard rocketry, multi-element planetary travel, and handmade satellites & walkable spherical mini-moons.

### Spacefaring Deliverables
- [ ] **Tier 5 Xenobotanical Manor & Tier 6 Spaceport Estate:**
  - Conservatory wing, rooftop observatory, **Launchpad**, **Orbital Tracking Dish**, and **Satellite Assembly Bay**.
- [ ] **Periodic Rocket Assembly & Flight:**
  - Multi-part cross-crafted Rocket (Elemental Hull + Creature-Sneeze Gaskets + Thruster Fuel + Dashboard Toaster).
  - Launch & landing transition sequence.
- [ ] **Off-World Exploration & Cross-Elemental Farming:**
  - Travel to additional procedurally generated **Planets & Natural Moons** with different Backbone Elements (`B`, `P`, `Bi`, `Se`).
  - **Zero-G Tinker-Cabin:** Safely transport alien seeds, soil nodules, and willing fauna back to your home Manor to breed **multi-element hybrids**.
- [ ] **Craftable Satellites & Custom Mini-Moons:**
  - **Utility Satellites:** *Weather-Chime Satellite* (on-demand rain/aurora), *Solar-Lens Mirror* (climate/growth boost), *Radio Relay Dish* (rare merchant landings + Barnaby's arc).
  - **Walkable Custom Mini-Moons:** Feed bulk resources into an **Orbital Core**, customize biome/element mix & gravity, launch into orbit, and fly up to farm on a **spherical `Jolt Physics` micro-world** with radial gravity and an optional NPC lighthouse-keeper.

### Exit Criteria
- Player can craft a rocket, fly to a second element's planet, bring an off-world species home, launch a functional Weather Satellite, and walk/farm on a handmade low-gravity Mini-Moon.

---

## Milestone 6: Content Completion, Audio, Optimization & Release Polish
**Goal:** Complete all 6 launch Backbone Elements, full 100-species variety, adaptive soundscape, compressed save/seed sharing, and release-grade performance.

### Polish & Ship Deliverables
- [ ] **Full 6-Element Launch Roster:** Complete **Silicon (`Si`)**, **Sulfur (`S`)**, **Boron (`B`)**, **Phosphorus (`P`)**, **Bismuth (`Bi`)**, and **Selenium (`Se`)** visual themes, fluids, and procedural rig/appendage library (~12–15 rigs per kingdom).
- [ ] **Adaptive `miniaudio` Soundscape:** Element-specific musical stems (glass marimbas, warm reeds, crystal chimes), creature voices, and cozy appliance SFX.
- [ ] **Persistence & Seed Sharing:** `zstd`-compressed save format storing multi-planet state, 100-species *Alchemapedia* logs per world, NPC arcs, and custom moon layouts + shareable offline **Planet Seed Text Codes**.
- [ ] **Performance & QA Pass:** RenderDoc GPU profiling, GPU instancing for grass/crops, memory leak & soak testing across multi-hour farm/orbital transitions, accessibility options (UI scaling, key remapping, cozy camera speed).

### Exit Criteria
- Clean release build passes end-to-end playthrough from Tier 0 Hut to Tier 6 Custom Mini-Moon across all 6 elements at stable 60+ FPS with zero crashes or progression soft-locks.
