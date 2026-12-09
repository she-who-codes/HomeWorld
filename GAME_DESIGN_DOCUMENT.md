# Game Design Document: *HomeWorld* (Working Title)

> [!NOTE]
> **Elevator Pitch:** *Animal Crossing* meets *Viva Piñata* on an alien periodic-table sandbox. Drop solo into a procedurally generated planet built from a non-carbon element (like Silicon, Sulfur, Bismuth, or Boron), cultivate 100 weird procedural flora and fauna without ever harming a single creature, befriend and hire eccentric NPCs, and cross-craft your way from a bare dirt hut and a shovel to a cozy modern home—and ultimately rockets, satellites, and custom-built moons.

---

## 1. High Concept & Design Pillars

| Attribute | Target |
| :--- | :--- |
| **Genre** | Cozy Open-World Farming, Creature-Care, Social & Cross-Crafting Sim |
| **Mode** | **Single-Player Only** (offline-first, deterministic world seeds) |
| **Art & Camera** | **Stylized 3D** — Expressive, tactile toy-like proportions (*Viva Piñata*) with a warm, gently curved horizon & customizable camera (*Animal Crossing: New Horizons*) |
| **Tech Target** | **Custom Open-Source Engine from Scratch** (C++20 + OpenGL 4.6 + Jolt Physics + Lua) |
| **Inspirations** | *Viva Piñata* (habitat attraction, weird feeding chains, tinkering), *Animal Crossing* (hut-to-home progression, deep NPC dialogue, cozy decor), *Astroneer* / *Outer Wilds* (playful endgame rocketry & tiny moons) |
| **Core Constraint** | **100% Pacifist Ecology** — Zero killing, trapping, or harming animals |
| **World Scale** | Procedural Non-Carbon Home Planet + Social Village Outposts + Endgame Planets, Moons & Craftable Satellites |
| **Catalog Target** | 100 unique procedural species per celestial body (50 Flora + 50 Fauna) |

### The Five Pillars
1. **Alien Yet Cozy (Stylized 3D):** Even when you are milking piezoelectric sap from a glassy fern or brushing static-wool off a floating bismuth-beetle, the vibe is warm, tactile, rounded, and inviting—chunky 3D silhouettes, expressive eyes, subsurface glow shaders, and storybook animations.
2. **Playful Ecological Alchemy (*Viva Piñata* Weirdness):** Crafting isn't just "smelt 3 ore." You grow a weird fruit, feed it to a creature that loves trumpets, collect the bouncy resin it sneezes out, cure it in a solar vat, and turn it into memory-foam couch cushions.
3. **Total Non-Violence:** Animals are neighbors, roommates, and quirky little suppliers—never meat or combat targets. Every animal drop comes from joy, snacks, music, grooming, molting, or mutualistic play.
4. **Living Social Neighborhood & Hired Hands:** You aren't stranded alone—a lively cast of quirky NPCs with deep, reactive dialogue move into the valley, trade with you, gossip about your weirdly named critters, and can be hired with coins or bartered goods to help run the farm.
5. **Hut-to-Cosmos Progression:** You begin with a leaky one-room hut and a battered starter shovel. Every modern comfort—running water, warm lighting, refrigeration, indoor plumbing, hi-fi music—and eventually **custom-built Rockets, Satellites, and Moons** must be invented out of your world's strange elemental biology.

---

## 2. The Periodic World Generator

When starting a new save, the player spins (or selects from) the **Xenobiology Periodic Wheel**, choosing a non-carbon **Backbone Element**. This single choice cascades across rendering, chemistry tags, tool behavior, and all 100 generated species.

### Playable Backbone Elements (Launch Roster Examples)

| Element | Planet Vibe & Palette | Soil & Fluid Analogues | Dominant Material Traits |
| :--- | :--- | :--- | :--- |
| **Silicon (`Si`)** | Sunlit pastel deserts, prism canyons, iridescent dunes | Quartz-loam, Liquid Silica-Gel springs | *Vitreous, Piezoelectric, Optical, Heat-Proof* |
| **Sulfur (`S`)** | Warm mustard-gold meadows, amber geysers, lilac skies | Brimstone-peat, Warm Sulfuric Broth | *Elastic, Aromatic, Thermoplastic, Luminescent* |
| **Boron (`B`)** | Mint-emerald crystal forests, glassy mist, pale blue rivers | Borax-silt, Liquid Borate dew | *Tensile, Lightweight, Flame-Tinted, Fibrous* |
| **Phosphorus (`P`)** | Twilight bioluminescent jungles, glowing moss terraces | Phosphate-humus, Glowing Phosphor-nectar | *Glow-Reactive, Energetic, Soft-Waxy, Reactive* |
| **Bismuth (`Bi`)** | Stepped rainbow terraces, geometric cliffs, cool teal oceans | Metallic-clay, Diamagnetic Mercury-safe pools | *Iridescent, Diamagnetic, Low-Melt, Terraced* |
| **Selenium (`Se`)** | Copper-rose highlands, photo-reactive clouds, silver lakes | Selenite-sand, Photo-conducting mist | *Photo-Electric, Flexible, Metallic-Silk, Solar-Charged* |

### How the Element Drives Gameplay Rules
Every planet maps its Backbone Element onto **4 Universal Progression Channels** so that *every* seed is playable and winnable from Hut to Modern Home, while feeling mechanically distinct:
1. **Structural Matter** (wood/stone equivalent -> walls, floors, beams, furniture frames)
2. **Soft & Flexible Matter** (cotton/leather/rubber equivalent -> bedding, cushions, gaskets, clothing, hoses)
3. **Fluid & Thermal Matter** (water/oil/glue equivalent -> hydration, adhesives, plumbing fluids, cooking bases)
4. **Energy & Signal Matter** (copper/electricity/silicon chip equivalent -> lights, motors, speakers, fridge cooling, smart appliances)

---

## 3. The 100-Species Procedural Ecosystem

To avoid "procedural soup" where 100 random creatures feel identical, the generator fills **100 Guaranteed Ecological Slots** per planet: **50 Flora** and **50 Fauna**. Each slot has a deterministic *functional role* in the crafting tree, while its silhouette, colors, diet, quirks, and weird byproduct are procedurally rolled from the planet's element.

### A. Procedural Flora (50 Species)
Split across **5 Botanical Niches (10 species each)**:
1. **Groundcovers & Grasses (10):** Fast-growing mats, mossy carpets, fiber reeds, forage tufts (vital for attracting starter fauna).
2. **Crop Stalks & Bulbs (10):** Tilled-soil crops grown from seeds/spores; edible snacks, starches, oils, and dyes.
3. **Shrubs & Bushes (10):** Multi-harvest bushes producing berries, pods, fuzzy tufts, or aromatic resins.
4. **Canopy Trees & Spires (10):** Large perennial structures giving timber-analogues, bark plates, sap taps, and shade zones.
5. **Exotic Symbiotes & Fungi (10):** Cave/night/pond flora—crystal mushrooms, floating lily-chargers, magnetic vines, and acoustic chimes.

**Cross-Pollination & Weird Gardening:**
- Planting two compatible Flora adjacent to each other can sprout **Hybrid Variants** (e.g., *Piezo-Reed* + *Honey-Bulb* = *Spark-Melon*).
- Flora require element-appropriate care instead of just plain water (e.g., misting with borate dew, vibrating with a tuning fork, or shading under a canopy).

### B. Procedural Fauna (50 Species)
Split across **5 Behavioral Niches (10 species each)**:
1. **Foragers & Nibblers (10):** Small, round ground creatures; easy early-game residents that shed fuzz, shells, or polished pebbles.
2. **Pollinators & Floaters (10):** Hovering, gliding, or ballooning critters; boost crop hybrid rates and drop silk, dust, or static-sparks.
3. **Burrowers & Diggers (10):** Gentle soil-turners; aerate plots, unearth deep elemental nodules, and produce clay/gel secretions.
4. **Herd & Heavy Beasts (10):** Large, lovable gentle giants; provide heavy structural plates, milk-analogues, magnetic wool, or steady bio-heat.
5. **Nocturnal & Rare Symbiotes (10):** Shy late-game marvels (harmonic singers, prism-weavers, cold-sink turtles) needed for high-tech modern appliances.

### C. *Viva Piñata*-Style Attraction & Zero-Harm Resource Loops

> [!IMPORTANT]
> **Hard Design Rule — No Harm Allowed:** There are no weapons, health bars on animals, meat drops, or culling mechanics. If a player ignores a creature, it simply wanders off to the wild wilderness happily; it never starves or dies.

How you invite and partner with each of the 50 Fauna:
1. **Visit Requirements:** Wild fauna roam the outer biomes. Once your farm meets their **Sighting/Visit Conditions** (e.g., *"Have 4 Sulfur-Clovers planted + 1 Warm Mud Puddle"*), they wander onto your homestead to inspect it.
2. **Resident Conversion:** Feed them their favorite snack or play their favorite chime/toy -> they put on a tiny bandana/collar tag and become a **Farm Resident**, gaining a procedurally generated name (e.g., *Bloop*, *Glimmer-Pip*, *Sir Fizz*).
3. **Pacifist Yield Mechanics (4 Weird Ways Animals Produce Resources):**
   - **Brush & Groom:** Use a Soft Brush or Sonic Comb to gather sheddings (glass-wool, iridescent scales, elastic fluff).
   - **Alchemy Belly (Feed-to-Craft):** Feed an animal a specific raw or cooked Flora -> its belly glows, it does a happy wiggle dance, and pops out a transformed resource (e.g., feed a *Brimstone Puffin* a *Mint-Crystal* -> it sneezes a **Vulcanized Rubber Ring**).
   - **Joy & Music Resonance:** Play an instrument, bounce them on a trampoline, or place a cozy pillow -> happy creatures radiate **Harmony Sparks** or weave **Dream-Silk**.
   - **Tinkering / Morphing:** Just like *Viva Piñata*, feeding a resident a *processed* item or bathing it in a special fluid transforms its subspecies color and upgrades its byproduct (e.g., a *Plain Quartz-Sheep* bathed in *Phosphor Tea* becomes a *Neon Quartz-Sheep* yielding **Fiber-Optic Fleece**).

---

## 4. Core Gameplay Loop

```mermaid
flowchart TD
    Explore["Explore Biome & Scan Species"] --> Plant["Till Soil & Cultivate Elemental Flora"]
    Plant --> Attract["Build Habitat & Attract Fauna"]
    Attract --> Care["Feed, Groom & Play With Fauna (Zero Harm)"]
    Care --> CrossCraft["Cross-Craft & Tinker Weird Ingredients"]
    CrossCraft --> UpgradeTools["Craft Elemental Tools & Processing Stations"]
    UpgradeTools --> UpgradeHome["Expand Hut Toward Modern Home"]
    UpgradeHome --> HireNPCs["Chat, Trade & Hire NPC Farmhands"]
    HireNPCs --> Rocketry["Build Rockets, Satellites & Custom Moons"]
    Rocketry --> Explore
```

### Minute-to-Minute Loop
1. **Morning Harvest & Crew Check-In:** Check your plots, assign or pay your hired NPC farmhands (via coins or trade bundles), brush your resident critters, and toss weird snacks into feeding troughs.
2. **Alchemy & Tinkering:** Collect saps, sneezes, sheds, and blossoms; feed them into your workbench, solar vat, or loom—or feed Stage-1 crafted snacks back to Stage-2 fauna.
3. **Socializing & Village Life:** Walk into the valley settlement or host visitors on your porch. Dive into rich, branching conversations, swap gossip, fulfill bizarre trade requests, and earn Coins or rare blueprints.
4. **Exploration & Cataloging:** Venture farther from the hut into outer elemental micro-biomes (e.g., Crystal Flats, Geyser Basins, Canopy Hollows) to discover missing slots of the 100-species **Alchemapedia**, dig up starter seeds, and lure shy species home.
5. **Decorating, Comforts & Spacefaring:** Place new furniture, wiring, pipes, and cozy touches in your expanding house. Higher **Home Comfort Score** attracts new NPCs, boosts stamina/inspiration, and eventually funds and powers your **Launchpad** for visiting new elements or launching handmade satellites and moons.

---

## 5. Cross-Crafting Progression & Tool Evolution

### Starting Loadout
- **Location:** A small clearing with a patched **Starter Hut** (1 dirt-floor room, a dim thermal ember, 1 wooden crate).
- **Inventory:** **1× Starter Shovel** (can dig holes, till basic soil, and gently scoop/relocate wild saplings).

### Elemental Tool Progression (All Craftable, All Peaceful)
Every tool is forged/grown from the current planet's elemental chain across 4 quality tiers (*Crude -> Refined -> Resonant -> Modern*):

| Tool | Primary Role | Weird Elemental Upgrade Example |
| :--- | :--- | :--- |
| **Shovel** | Digging puddles/ponds, tilling soil, transplanting bushes | *Bismuth Terracer* (shapes stepped terraced beds in one swing) |
| **Hydrator / Mist-Can** | Watering/misting crops with planet-appropriate fluids | *Sulfur Vaporizer* (auto-mists a 3×3 cloud of warm mineral steam) |
| **Gentle Groomer** | Brushing, shearing, or dusting fauna without discomfort | *Piezo-Comb* (gathers wool while charging static-cells!) |
| **Harmonic Instrument** | Waking/soothing flora, calling fauna, triggering Joy drops | *Boron Glass-Flute* (plays chords that bloom nocturnal flowers) |
| **Grafting Trowel** | Cross-pollinating adjacent flora into new hybrid species | *Prism Splice-Pen* (guarantees rare mutated seed pods) |
| **Tinker-Satchel** | Safely carrying willing small fauna or packing fragile spores | *Zero-G Bubble Sling* (floats large beasts gently to new pens) |
| **Elemental Scanner** | Filling the 100-species *Alchemapedia* & inspecting soil stats | *Bio-Recipe Lens* (shows what an animal will yield if fed X) |

---

## 6. Worked Example: From Hut to Toaster on a *Sulfur (`S`)* Planet

To illustrate how procedural cross-crafting stays logical, funny, and rewarding:

1. **Tier 0 (Hut & Shovel):** Dig a shallow pit near a warm Sulfur vent; plant wild **Brimstone Reeds** (Flora #04).
2. **Tier 1 (First Fauna):** The reed patch attracts a **Gloop-Toad** (Fauna #02), which loves damp sulfur moss. Brush its back to get **Sticky Wax-Slime**. Combine Wax-Slime + Reeds at the camp bench -> **Waterproof Reed Thatch** (upgrades Hut roof + crafts your **Mist-Can**).
3. **Tier 2 (Alchemy Belly):** Grow **Spark-Peppers** (Flora #19) using your Mist-Can. Feed a Spark-Pepper to a **Puff-Beetle** (Fauna #14). It hiccups loudly and drops a **Vulcanized Elastic Band**. Craft Bands + Carved Shale -> **Foot-Pump Bellows** & **Starter Loom**.
4. **Tier 3 (Power & Plumbing):** Cross-breed *Spark-Peppers* with *Glow-Lichen* (Flora #33) -> **Arc-Pod**. Feed Arc-Pods to a **Static-Llama** (Fauna #29) and brush it with a *Copper-Root Comb* -> **Insulated Bio-Wire** + **Charged Fleece-Battery**.
5. **Tier 4 (Modern Comforts):** Combine **Insulated Bio-Wire** + **Vulcanized Gasket** + **Heat-Resistant Ceramic Shell** (from a Burrower's baked clay-mound) -> craft a working **2-Slice Alien Toaster** and **Warm Ceiling Lamp** for your tiled kitchen!

*(On a **Silicon** planet, the exact same Toaster recipe tier exists structurally, but uses Piezo-Quartz filaments, Vitreous Glass panes, and Gel-Snail insulator slime instead!)*

---

## 7. Homestead Progression: Hut Dweller to Modern Home

Each house tier requires crafted structural materials plus a target **Comfort & Utility Milestone** (power, plumbing, climate, ambiance):

| Tier | Home Stage | Visual & Living Upgrades | Key Unlocked Comforts & Systems |
| :--- | :--- | :--- | :--- |
| **Tier 0** | **Leaky Dirt Hut** | 4×4 patch, straw/thatch roof, open firepit, 1 crate | Basic sleeping mat, hand-crafting menu, Starter Shovel |
| **Tier 1** | **Elemental Cabin** | Solid walls & wood/crystal plank floor, porch, mailbox | Proper Workbench, Seed Rack, Basic Kitchen Pot, Tool Wall |
| **Tier 2** | **Crafty Cottage** | 2 rooms + kitchen nook, glass windows, fenced garden | Fluid-Siphon Sink (early plumbing), Fermentation Vat, Loom, Bed |
| **Tier 3** | **Electrified Homestead** | 2 stories or wide wing, attic workshop, porch lights | Elemental Generator, Warm Lighting, Cold-Box Fridge, Automated Sprinklers |
| **Tier 4** | **Modern Cozy Home** | Full kitchen, tiled bathroom, cozy living room, carpet/wallpaper | Shower/Bathtub, Oven & Toaster, Hi-Fi Record Player, Sofa & TV/Holo-Screen |
| **Tier 5** | **Xenobotanical Manor** | Conservatory wing, rooftop observatory, guest quarters | Climate Control, Full Comfort Suite, Guest Hosting, Space-Grade Foundry |
| **Tier 6** | **Spaceport Estate** | Backyard Launchpad, Orbital Tracking Dish, Satellite Assembly Bay | **Periodic Rockets**, Craftable Satellites & Mini-Moons, Interplanetary Trade |

### Why Modern Comforts Matter (Mechanical Payoff, Not Just Cosmetic)
- **Plumbing (Sink / Shower / Bath):** Washing off elemental dust restores full Stamina, grants a "Fresh & Sparkly" buff (fauna approach you faster & NPCs compliment your hygiene!), and enables clean indoor cooking.
- **Kitchen Appliances (Fridge / Stove / Toaster):** Preserves perishable flora indefinitely and lets you cook **Gourmet Weird Snacks**—which serve both as high-tier Fauna treats and prized **NPC Trade/Salary Payments**.
- **Lighting & Climate Control:** Keeps nocturnal or temperature-sensitive indoor conservatory plants thriving regardless of outside weather.
- **Music & Living Room Decor (Record Player / Plush Couch):** Invites resident fauna *and* NPC neighbors indoors to lounge on your rugs, unlocking special couch-chat dialogue events and boosting daily **Harmony Sparks**.

---

## 8. Social World, Extensive NPC Dialogue & Hired Help

Unlike lonely survival crafters, the planet is dotted with quirky settlers, stranded researchers, and eccentric homesteaders who give the world *Animal Crossing*-level heart and humor.

### A. Cast & Personality System (Extensive Dialogue Engine)
NPCs aren't static vending machines—each core villager and wandering visitor features a **multi-layered dialogue bank** (hundreds of contextual lines, multi-part personal arcs, and branching player responses):
- **Dynamic Context Awareness:** NPCs comment on the *exact* Backbone Element of your planet (*"Honestly, Silicon dust gets in my teeth, why don't we have soft mud here?"*), today's weather, the specific appliances you just installed, and the procedurally named animals living in your yard (*"Tell Sir Fizz to stop sneezing rubber bands onto my porch!"*).
- **Multi-Stage Personal Stories:** Raising friendship unlocks 5+ heart chapters per NPC—helping an anxious Astrogator rebuild their courage, assisting a retired Chef in inventing a non-carbon soufflé, or mediating a silly rivalry between two neighbor botanists.
- **Visitor & Move-In Loop:** Starting with 2–3 nearby neighbors, upgrading your Home Comforts and building cozy **Guest Pods / Village Plots** attracts up to 10+ permanent residents plus rotating traveling oddity merchants.

### B. Economy, Coins & Hiring NPC Farmhands
There is **no passive creature-slavery automation**—if you want farm chores automated, you **hire NPCs** who physically walk your farm, chat with your animals, take tea breaks, and get the job done!

| Payment Option | How It Works | Best Used For |
| :--- | :--- | :--- |
| **Planetary Coins** | Earned by selling surplus crops, weird creature byproducts, or artisan furniture at the Village Post / Shipping Crate | Reliable daily wages for routine chores (watering, harvesting, grooming) |
| **Trade & Barter Contracts** | Specific weird item requests (*"Bring me 2 Glow-Jams & 1 Elastic Cushion and I'll tend your East Field all week!"*) | Saving coins early-game or hiring specialized master NPCs for cross-pollination & rocket prep |

**Hireable Work Roles:**
- **Garden Tender:** Waters/mists/tunes assigned crop zones and harvests ripe produce into your Silo.
- **Critter Sitter:** Brushes resident fauna, refills feeding troughs, and gently collects sheddings/Alchemy Belly drops.
- **Splicer Apprentice:** Maintains adjacent cross-breeding plots and tags newly sprouted hybrid seeds.
- **Launch Engineer (Late-Game):** Assembles fuel canisters, repairs orbital dish components, and preps your rocket for takeoff.

### C. Sample Cast of 8 Core NPCs

| Name & Vibe | Dialogue Style & Personality | 5-Chapter Personal Arc | Hireable Role & Preferred Pay |
| :--- | :--- | :--- | :--- |
| **Dr. Bramwell "Bram" Silt**<br>*Anxious Xenobotanist (bespectacled tortoise-alien)* | Rapid-fire botanical trivia, nervous throat-clearing, ecstatic rambling whenever you discover a hybrid plant. | Overcome imposter syndrome to co-author the *Multi-Element Flora Atlas* with you. | **Splicer Apprentice** — Prefers rare hybrid seeds or herbal teas (Trade), or moderate Coins. |
| **Pippa Sparkwrench**<br>*Upbeat Tinker-Mechanic (soot-smudged otter-alien)* | Fast-talking engineering puns; treats your kitchen toaster like high art and names every wrench. | Rebuild her busted landing pod into an orbital maintenance skiff. | **Launch Engineer & Station Maintainer** — Loves elastic gaskets, bio-wires, and Coins. |
| **Chef Mallow**<br>*Eccentric Alchemical Baker (fluffy cloud-creature in a crooked toque)* | Poetic tasting notes for non-carbon food (*"A crisp quartz snap with a static-tingle finish!"*). | Host the *First Interplanetary Non-Carbon Bake-Off* in your upgraded kitchen. | **Critter Sitter & Gourmet Feeder** — Barters for weird fruits, saps, and sweet snacks. |
| **Barnaby Loam**<br>*Grumpy-Sweet Old Gardener (mossy-bearded badger-golem)* | Gruffly insists he hates "noisy glitter-bugs" while secretly knitting tiny scarves for your resident fauna. | Reconnect with his estranged moon-faring niece via your late-game Radio Relay Satellite. | **Garden Tender** — Reliable daily Coin wages or warm home-cooked stews. |
| **Lyra Chime**<br>*Dreamy Acoustic Nomad (tall crane-like synth-bard)* | Gentle, musical metaphors; describes every planet's element as a musical key and reads creature moods by pitch. | Record a 5-movement *Planetary Symphony* sampled from all 50 fauna species. | **Harmony Attendant** — Plays chimes to boost Joy drops; accepts Harmony Sparks or Coins. |
| **Captain Oru**<br>*Retired Astrogator (velvet-coated star-beetle)* | Tall tales of bismuth hailstorms and zero-G tea parties; hilariously suspicious of smart-fridges until he tries ice cream. | Chart safe orbital trajectories so you can launch custom Mini-Moons. | **Expedition Scout** — Gathers outer-biome wild seeds; prefers gourmet snacks & collectibles. |
| **Tilly Coinpurse**<br>*Dramatic Oddities Peddler (sleek magpie-raccoon with a hover-trunk)* | Theatrical sales pitches, unstoppable neighborhood gossip about your named animals, secret soft spot for shiny rocks. | Upgrade her wandering push-cart into a permanent, lantern-lit *Village Bazaar*. | **Head Merchant & Trade Broker** — Buys farm surplus, sells rare decor, brokers barter deals. |
| **Kip Solis**<br>*Cozy Interior Architect (pastel-sweater axolotl-lizard)* | Passionate opinions on rug layering, mood lighting, and why indoor plumbing is the peak of civilization. | Co-design your Tier 5 *Xenobotanical Manor* conservatory and moon-habitat pods. | **Homestead Carpenter** — Pre-crafts walls, tiles, and furniture sets for Coins + bulk raw materials. |

---

## 9. Endgame Spacefaring: Rockets, Worlds & Craftable Satellites

Reaching **Tier 5–6** transforms your cozy farm into a whimsical backyard space program (*Animal Crossing* meets *Outer Wilds* / *Wallace & Gromit* rocketry):

### A. Cross-Crafting a Periodic Rocket
Every planet's unique elemental chain culminates in a **Rocket Blueprint** built entirely from weird farm alchemy:
- **Hull:** High-tensile structural plates (e.g., *Boron-Fiber Composite* or *Vitreous Quartz-Shell*).
- **Seals & Cabin Comforts:** Vulcanized creature-sneeze gaskets + plush soundproofing cushions + your own Toaster bolted to the dashboard.
- **Thruster Fuel:** Refined energy pods (e.g., *Compressed Phosphor-Nectar* or *Piezo-Spark Cells*).

### B. Launching to Other Planets & Moons
- **New Elemental Worlds:** Blast off to newly generated planets or natural moons anchored to *different* Periodic Table elements (each with its own fresh 100 species!).
- **Cross-Elemental Farming:** Bring home alien seeds, soil samples, and willing fauna passengers in your **Zero-G Tinker-Cabin** to combine *Sulfur* flora with *Bismuth* fauna back at your main Manor—creating impossible multi-element hybrids!

### C. Craftable Satellites & Artificial Moons ("Build-Your-Own Orbitals")
Using the **Satellite Assembly Bay**, you can construct custom celestial bodies on your launchpad and rocket them into orbit around your home planet:

1. **Utility Satellites (Orbital Farm Buffs):**
   - *Weather-Chime Satellite:* Broadcasts harmonic frequencies to trigger gentle rain, misty mornings, or aurora nights on demand.
   - *Solar-Lens Mirror:* Beams concentrated warmth onto cold plots or speeds up nocturnal/diurnal plant cycles.
   - *Radio Relay Dish:* Tunes into distant spacefaring NPC merchants, inviting rare traveling villagers to land near your farm.
2. **Craftable Mini-Moons (Rocketable Micro-Worlds):**
   - Pour massive late-game quantities of elemental stone, gel, and soil into an **Orbital Core** to physically manufacture a tiny, spherical, walkable **Custom Mini-Moon** (choosing its element mix, gravity feel, and biome theme).
   - Launch it into orbit, then **hop in your Rocket and fly up to visit your handmade moon!** Plant an exclusive rooftop conservatory, move your favorite critters onto a low-gravity sanctuary, or invite an NPC neighbor to be the sole eccentric lighthouse-keeper of your personal moon.

---

## 10. Stylized 3D Art, UI & *Alchemapedia* Philosophy

### Stylized 3D Visual & Audio Direction
- **Tactile Toy-Box Look:** Soft, rounded 3D meshes with crisp stylized outlines or painterly PBR materials (glossy silica glass, matte sulfur clay, iridescent bismuth steps) so every element *looks* physically distinct to touch.
- **Expressive Creature & NPC Rigs:** Oversized eyes, bouncy squash-and-stretch animations, silly idle quirks (tapping feet, sniffing flowers), and visible accessories (tiny bandanas on resident animals, toolbelts on hired NPCs).
- **Reactive Soundscape:** Cozy acoustic/synth soundtrack that subtly swaps instruments based on the planet's element (glass marimbas on Silicon, warm brass/reeds on Sulfur, crystalline chimes on Boron).

### The *Alchemapedia* & UI Clarity
Because 100 species are procedurally generated per planet (plus off-world discoveries!), the player needs crystal-clear tools so experimentation feels joyful rather than frustrating:
- **The *Alchemapedia* (100-Page Field Guide per World):** Divided into *50 Flora* and *50 Fauna*, with a multi-planet tab once you launch rockets. Shows 3D spinning silhouettes for undiscovered species with vague habitat hints (*"Found near warm pools at dusk"*).
- **The Reaction Web:** Once you test feeding Flora X to Fauna Y (or cross-pollinating two plants), the Alchemapedia permanently records that weird recipe card—including a funny doodle and an NPC flavor quote!
- **Tactile Hinting:** Wild animals display thought-bubbles showing the icon of a plant or habitat feature they're curious about (*Viva Piñata* style), guiding the player organically without heavy text tutorials.

---

## 11. Custom Engine & Open-Source Tech Stack (From Scratch)

*HomeWorld* is built from scratch in **C++20** on **OpenGL (4.5/4.6 Core Profile)** using a clean, modular open-source stack—giving deterministic performance and total control over procedural 3D creature assembly, curved-horizon shaders, and planetary/orbital transitions without commercial engine bloat.

### A. Locked Architecture: C++20 Core + Lua Gameplay/Dialogue
- **Core Engine (`C++20` + `CMake` + `vcpkg`/`FetchContent`):** Renderer, `EnTT` ECS, `Jolt Physics`, procedural mesh/terrain generation, and `miniaudio` sound mixing.
- **Data & Scripting (`Lua` via `sol2` + `nlohmann/json`):** NPC branching dialogue trees, 5-chapter story arcs, barter contracts, and the 100-species reaction/tag tables—allowing fast content iteration without recompiling C++.

### B. 3D Physics: `Jolt Physics` (Open-Source, MIT)
- Because **Box2D** is strictly 2D and *HomeWorld* is **Stylized 3D**, the engine uses **`Jolt Physics`** *(MIT, C++)* for 3D character controllers on terraced terrain, bouncy creature hops, tossed snacks rolling down slopes, and **radial low-gravity spherical Mini-Moons** in Tier 6.

### C. Curated Open-Source Stack (Permissive Licenses Only)

| Subsystem | Library | License | Purpose in *HomeWorld* |
| :--- | :--- | :--- | :--- |
| **Window, Input & Context** | `GLFW` (or `SDL3`) | zlib | OpenGL window creation, keyboard/mouse/gamepad input, file dialogs |
| **OpenGL Loader & Math** | `GLAD2` + `GLM` | MIT | OpenGL 4.6 Core loading, vectors, quaternions, camera & shader matrices |
| **3D Models & Textures** | `cgltf` + `stb_image` | MIT | Loading modular `.glb/.gltf` creature rigs, appendages, furniture, and textures |
| **Entity Component System** | `EnTT` | MIT | Cache-friendly iteration over crops, wandering fauna, NPCs, and farm tiles |
| **3D Physics** | `Jolt Physics` | MIT | Player/NPC movement, terrain/porch colliders, tossed snacks, mini-moon gravity |
| **Audio** | `miniaudio` | MIT-0 | Elemental adaptive music stems, creature chimes, toaster *dings*, rocket rumble |
| **UI & Debug Tooling** | `Dear ImGui` (dev tools) + `RmlUi` / SDF UI (`msdf-atlas-gen`) | MIT | Stylized *Alchemapedia* pages, dialogue boxes, barter menus, and live shader/world editors |
| **Data, Scripting & Saves** | `nlohmann/json` + `sol2` (Lua) + `zstd` | MIT | Compressed save games, NPC dialogue trees, and procedural 100-species seed tables |

---

## 12. Scope Guardrails & Technical Feasibility

To ensure a 100-species procedural 3D game with deep NPCs and rocketry is actually fun and shippable:
- **Modular Procedural 3D Parts + Shader Chemistry:**
  - Build ~12–15 base skeletal rigs per kingdom (Flora & Fauna), each with swappable 3D appendages (ears, antennae, shells, petals, tails), procedural color/material shaders driven by the Backbone Element, and parameterized animations.
  - Yields hundreds of distinct, lovable 3D silhouettes while keeping rigging and animation scope finite.
- **Tag-Based Crafting Graph:**
  - Recipes don't hardcode 10,000 combinations; instead, the world generator assigns **16 Universal Crafting Tags** (e.g., *Binder, Elastic, Conductive, Sweet, Glow, Rigid-Plate, Insulator, Solvent*) across the 100 generated species, guaranteeing every tier of tools, modern appliances, NPC trade contracts, and rocket parts has multiple valid weird paths to craft!
- **Dialogue Template + Handcrafted Core:**
  - Handcraft rich, distinctive personality scripts and multi-stage arcs for the core NPCs, while using clean contextual token injection (inserting today's weather, your planet's element name, or your animal's custom nickname) so conversations feel eerily specific without sacrificing comedic writing quality.
- **Cozy Pacing:**
  - No fail states, no crop rot penalties if you take a day off to chat with neighbors or fly to a moon, and optional "Planet Seed Sharing" via text codes so friends can play the exact same generated Periodic Planet solo and compare how absurd their farms look.

---

## 13. Recommended Next Steps (See `MILESTONES.md`)

Full engineering and production milestones—from Milestone 0 (*C++20 + OpenGL + Jolt* foundation) through Milestone 6 (*Polish & Release*)—are tracked in [`MILESTONES.md`](./MILESTONES.md).
