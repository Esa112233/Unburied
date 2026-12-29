# Unreal art guide

This guide is only for the Unreal version. It uses Unreal's strength, which is live light on real 3D rooms. **Every piece is modelled in 3D, but its colours are painted by hand.**

The project is on Unreal Engine 5.7.4. Stay on it. Version 5.8 adds [toon shading](https://dev.epicgames.com/documentation/en-us/unreal-engine/unreal-engine-5-8-release-notes), but Epic marks it as experimental, and this look doesn't need it.

## How a room is put together

Rooms are built from a kit, so six rooms share most of their pieces. A script places the kit from the room data, and a person dresses the result.

| Part | What it is | How many for the first realm |
| --- | --- | --- |
| Floor | Slabs in 1, 2 and 3 m sizes, with bevelled, uneven edges | 9 |
| Walls | Tall pieces 2 and 4 m wide, corners, and low front edges | 12 |
| Doors | Frame, two leaves, carved reward symbol | 1 set |
| Blocks | Raw stone and workbenches that fit the block sizes in the room data | 8 |
| Landmarks | One large sculpture for each room | 6 |
| Props | Tools, lamps, chains, pots, stone hands | 25 |
| Rubble | Chips, stones and dust piles, scattered automatically | 10 |
| Floor marks | Cracks, stains, scratches, dust and moss as decals | 15 |
| Backdrop | Large, simple cave shapes behind and below the room | 5 |
| Front edge | Dark rocks and chains near the camera | 6 |

### How much detail each piece needs

At 1080p the camera shows about 105 pixels for each metre. **A texture with 256 pixels per metre is already enough for 4K.** Put more work into shape and less into texture size.

- **Bevel every edge.** Perfectly sharp corners catch no light and look fake.
- **Break the outline.** Chip corners and let pieces lean slightly.
- **Sculpt large damage only.** Cracks thinner than 2 cm can't be seen.
- **Turn on Nanite** for landmarks, walls and statues. Leave it off for see-through pieces and characters.

## Materials

Most of the look comes from one shared material that every environment piece uses. Making it first keeps the whole game consistent.

### What the main material does

1. **Painted colour.** The base texture already has soft shadows and edge highlights painted in.
2. **Three blended layers.** Clean stone, dusty stone and jade-veined stone. A person paints between them on the model, and the edges between layers follow the texture's height.
3. **Darker towards the floor.** The lowest metre of each wall fades towards the shadow colour. This anchors pieces to the ground.
4. **Large colour changes.** A soft pattern about 6 m wide shifts hue and brightness, so repeated tiles don't show.
5. **Tinted shadows.** Darker areas move towards the realm's shadow colour, and never reach plain black.
6. **Dull surfaces.** Roughness stays between 0.7 and 1. Only jade, metal edges and wet stone shine.
7. **Small differences for each copy.** Every placed piece gets a random shift in brightness and hue.

An artist who built a painted harbour for a top-down camera [used a similar custom material, and brightened the shadows to keep the painted look](https://80.lv/articles/creating-hand-painted-3d-harbor-scene-designed-around-gameplay/). He also simplified his floor over time, because it was too busy.

### Textures to paint

| Texture | Size | Used for |
| --- | --- | --- |
| Stone floor | 2048, covers 4 m | Floors |
| Carved wall | 2048, covers 4 m | Walls and blocks |
| Trim sheet | 2048 | Edges, borders, steps and door frames. One sheet covers them all |
| Wood and rope, metal | 1024 each | Props |
| Decal sheets | Two at 2048 | Cracks, stains, dust, carved marks |
| Landmarks | 2048 each | One for each sculpture |

Paint by hand over baked shadows. Filters alone give an even, machine-made look.

### Ink lines

- **Characters:** a second copy of the model, turned inside out and pushed out slightly, set as the Overlay Material. Aim for 1.5 to 2 pixels on screen.
- **Rooms:** a light post-process line where one object ends and a farther one begins. Keep it at about 30% strength, and leave it off inside surfaces.
- **Painted lines** in the textures do the rest. They look better than automatic ones, because they can vary in thickness.

## How to build a room

1. **Generate the grey room** from the room data, and play it. Lock the layout.
2. **Paint over a screenshot.** Take one from the game camera and paint the finished room on top. This is the target for the steps below.
3. **Place the kit.** The script swaps grey blocks for kit pieces.
4. **Place the landmark** in the far corner, where the camera sees it on entry.
5. **Light it now,** before adding props. A room that looks good with light and large shapes only needs a few props.
6. **Dress the edges.** Group props in odd numbers, and give each group a story: a carver left lunch here, or a statue fell there.
7. **Blend the joins.** Put dust, rubble or a decal wherever two pieces meet.
8. **Paint the material layers,** with dust in corners and worn paths between the doors.
9. **Add the front edge, backdrop and mist.**
10. **Check it** with Morrow and six enemies fighting, then remove anything that gets in the way.

## Light

These numbers are starting points. Change them while looking at the target painting.

| Setting | Start with | Why |
| --- | --- | --- |
| Exposure | Manual | Automatic exposure changes the painted colours during a fight |
| Main light | One large, cool spotlight from the upper left, with soft shadows | Gives every object a light side and a dark side |
| Lamps | Warm lights at 2,400 K, reaching 6 to 8 m | The accent colour, and places to fight in |
| Fill | Sky light at 0.3 to 0.5, tinted green | Stops shadows turning black |
| Rim | A weak light from behind, on the upper right, that only affects characters | Separates them from the floor |
| Bounced light | Lumen on | Lamp light colours the walls next to it |
| Mist | Height fog with volumetric fog, thin, starting below the floor | Gives depth and visible light shafts |
| Lights with shadows | 4 to 6 in view | More costs too much time per frame |

**Final colour:** a little more contrast and about 5% more saturation. Use a soft vignette and glow at 0.3. Turn off motion blur, film grain and colour fringing, because they smear the painted detail.

Keep MegaLights off. Epic only calls it ready for production from version 5.8.

## How to make a character

1. **Paint a concept sheet:** front, side and back, plus the character at its real size of 135 pixels.
2. **Block out the shape** and check it from the game camera as a solid black shape, in eight directions.
3. **Sculpt it** in Blender or ZBrush. Exaggerate folds, hands and armour edges.
4. **Build the game model** with clean loops around every joint. Keep the linen strips and coat tails as separate parts.
5. **Bake helper maps:** contact shadow, edges, thickness, height and direction.
6. **Paint in grey, then add colour,** with [this workflow](https://creativebloq.com/how-to/create-stylish-hand-painted-character-art-in-3d) as a guide. Shadows go cool and lights go warm.
7. **Paint the ink** on its own layer: deep folds, overlaps, under the chin and belt.
8. **Import it** onto one shared skeleton for Morrow and the Tenant, so they share animations.
9. **Set up the material:** painted colour, light in three soft steps, tinted shadows, rim, and a separate glow for scars.
10. **Add moving cloth.** Use Chaos Cloth for the Tenant's coat, and simple bone chains for linen strips and hair.
11. **Test it** in the finished room, at real size, before animating.

### Limits for each character

| Character | Triangles | Textures | Bones | Animations |
| --- | --- | --- | --- | --- |
| Morrow | 40,000 | Two sets at 2048 | 90 | 30 |
| Tenant | 45,000 | Two sets at 2048 | 90, shared with Morrow, plus cloth | 26 |
| Soldier | 20,000 | One set at 2048 | 45 | 14 |
| Crawler | 12,000 | One set at 1024 | 40 | 12 |
| Tendril | 10,000 | One set at 1024 | 24 | 8 |

Make three looks for soldiers and crawlers by swapping heads, shields and damage.

## Animation

The hit times stay in the data files. Play each animation at the speed that makes it fit, and never let an animation event cause damage. Morrow's movement also stays in code, so turn root motion off.

### Morrow's list

| Move | What makes it look good |
| --- | --- |
| Idle, two variations | Breathing, weight shift, looking at the nearest exit |
| Run with starts, stops and turns | Blend by speed and lean angle. Feet don't slide at 6 m/s |
| Attack 1, 2 and 3 | Each starts from the last one's end pose. The third steps forward and holds |
| Special | Deep crouch, one stretched frame, long slide to a stop |
| Drift | The body breaks into linen and smoke, then reforms |
| Cast | A fast flick, with shoulder and hair following |
| Hurt, four directions | Played on top of whatever Morrow is doing |
| Death, one for each cause | Cut, crushed and torn. The camera moves 10% closer |
| Return | Pulls themselves out of the dust |

### Rules for every attack

- **Wind-up:** move opposite to the strike and hold the last pose briefly. Enemies hold it long enough to read. Morrow barely holds it at all.
- **Strike:** one or two frames, with the arm and sword stretched up to 1.3 times.
- **Follow-through:** the weapon passes the target. The hips lead, then the chest, arm and sword.
- **Settle:** cloth and hair arrive last, and overshoot a little.

Movement capture is a fair starting point, and Hades used it for much of its animation. Exaggerate the poses afterwards, because raw captures look weak from a high camera.

## Effects

Build effects in Niagara from hand-drawn textures. Every effect has a bright core, a drawn shape, small pieces and a trace that stays behind.

### What happens when a hit lands

| Time | What the player sees |
| --- | --- |
| 0 ms | Both characters freeze for 50 ms, or 90 ms on the third hit |
| 0 ms | The enemy turns white for 60 ms |
| 0 ms | A drawn impact shape, turned along the swing, with a light that flashes for 80 ms |
| 0 to 100 ms | The camera kicks in the direction of the hit, then settles |
| 0 to 400 ms | 10 to 20 chips fly, bounce and come to rest |
| 50 to 400 ms | The enemy is pushed back, dust trails from its feet, and nearby chains swing |
| After | A scratch or crack decal fades out over 8 seconds |

### Effects to build

- **Sword slash:** a curved mesh with a drawn texture that tears away from the tail. It lights the floor under it.
- **Special:** a tear along the path, with stone dust lifted on both sides.
- **Drift:** ribbons of linen, a smoke copy of Morrow at the start and a ring of dust at the end.
- **Cast:** a silver splinter with a ribbon trail and a small light. It stays stuck in the enemy.
- **Danger markers:** a red decal that fills outwards with a rough ink edge. It is full exactly when the hit lands.
- **Enemy arrival:** a cracking decal, a column of dust, and stone pieces that lift and join into the enemy.
- **Soldier death:** real stone pieces that break along the painted cracks, then sink into the floor.

## Making rooms feel alive

Every room needs at least seven of these running all the time:

- Lamp flames with moving light and shadows
- Dust in the light shafts, disturbed when someone runs through it
- Dust falling from the ceiling after heavy hits
- Chains, ropes and cloth that react to nearby fights
- A slow pulse of light through the jade veins
- Mist flowing around feet and blocks
- Water drops, ripples and wet stone
- Props that break into pieces
- Footsteps with dust, sound and light prints
- One rare surprise per room, such as a statue whose head has turned

## Files and speed

Art files in Unreal are binary, so GitHub can't show what changed in them. Handle them like this:

- **Keep the originals** in `ArtSource`: Blender files, sculpts and layered paintings. Store them with Git LFS.
- **Import with a script,** `Tools/ImportArt.py`, so every texture and model gets the same settings.
- **Put finished assets** in `Content/Art/<Place>/<Kind>`, with names like `SM_FirstRealm_Wall_4m_A`.
- **Generate rooms from data.** The dressing for each room goes in its own sublevel, so changing a layout never deletes a person's work.
- **Let one person work on a room at a time.**

Add this line to `AGENTS.md`, because its rule 5 tells the AI to avoid art files:

> Files in `Content/Art` are allowed when an art ticket asks for them. Import them with `Tools/ImportArt.py`, and never change a room's layout or a hit time to suit the art.

### Speed limits

| Measure | Limit on the test laptop |
| --- | --- |
| Frame rate | 60 frames per second with 20 enemies |
| Graphics time | 13 ms per frame |
| Draw calls | 1,500 |
| Graphics memory | 4 GB |
| Loading the next room | Under 1 second |

Measure with `stat unit` and `stat gpu` after every finished room, not at the end.

## If it still looks wrong

| Problem | Usual cause | Fix |
| --- | --- | --- |
| It looks like a default Unreal scene | Shiny materials and grey light | Raise roughness, tint the fill light, use the painted material |
| It looks like plastic toys | Smooth colours with no brush marks | Repaint by hand, and add ink in the folds |
| It looks flat | No main light direction | Turn the other lights off, and start again from one light |
| It looks messy | Detail is spread evenly | Clear the middle of the floor, and group props at the edges |
| Tiles repeat | No large colour changes | Strengthen the 6 m pattern, and add decals and rubble |
| Characters get lost | Same brightness as the floor | Darken the floor, and strengthen the rim light |
| Attacks feel weak | No freeze, no push, late sound | Check the hit timing table |
