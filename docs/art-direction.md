# Art direction

Every place is built from something that was once alive, and the player should feel that before they work it out.

## The quality bar

**The game must look as finished as Hades.** Simple shapes, flat colours and default materials are not acceptable in anything a test player sees. They are only allowed while a room's layout is still being tested.

This is about the level of finish. Unburied needs its own characters, rooms and interface, so nothing gets copied from Hades.

### Why the current graphics look basic

3D and lighting are not the problem. These things are missing:

| What you see now | What finished games have instead |
| --- | --- |
| Plain blocks and capsules | Sculpted shapes with bevels, damage and a clear outline |
| One flat colour for each object | Painted shadows, midtones, highlights and edge lines on every surface |
| The same tile everywhere | Large, medium and small details, with quiet areas between them |
| Rooms that end in black | Scenery in front of and behind the room |
| Characters that slide | Weight, wind-up, follow-through, and cloth and hair that lag behind |
| Still air | Dust, flames, water and small movements in every part of the room |
| Even light | One main light, a cool shadow colour, and a bright rim around characters |

Code alone can't make these. They come from sculpting, painting and animating. Code then puts them on screen.

### How Hades gets its look

- **The rooms are mostly paintings.** [Supergiant says](https://steamcommunity.com/app/1145360/discussions/0/1738883810796606862) most of the environment art is hand-painted in 2D.
- **The characters start as 3D models.** The team animated them, then turned them into still frames. One bow shot is [104 frames from 32 angles](https://steamcommunity.com/app/1145360/discussions/0/1864993755183591660).
- **The black lines are painted by hand.** Their 3D artist [sculpts from the portrait, bakes the shadows, blocks in colour, then paints the linework on top](https://gamedeveloper.com/art/learn-how-supergiant-brought-i-hades-i-hand-painted-characters-to-life).
- **Ink was partly a practical choice.** Their art director found [pen and ink faster than a painterly style](https://mcvuk.com/business-news/behind-the-art-of-hades-we-value-artistic-integrity-and-excellence-in-artistic-craft-at-supergiant-however-were-first-and-foremost-a-game-design-lead-team/), which mattered with so much to make.
- **It took a team.** That article credits six artists, plus contractors. It counts 68 models, 1,400 environment textures and about 942,000 animation frames.
- **Hades II changed the method.** It [draws 3D characters live](https://www.digipen.edu/showcase/news/hades-2-graphic-programmer) and uses less memory. Unburied should do the same.

### Style rules

1. **Big shapes first.** Each object must be recognisable as a solid black shape.
2. **Ink the shadows.** Use dark, nearly black shapes in the deepest folds and under edges. Lines get thicker on the shadow side and disappear in the light.
3. **Paint three steps of light.** Every surface has a shadow, a midtone and a light, plus a small highlight. Shadows shift towards blue or green, and lights towards yellow.
4. **Keep the floor quiet.** It carries less contrast than anything that moves. Put detail at the edges of the room, not in the middle.
5. **One main colour and one accent per place.** The accent covers less than 10% of the screen.
6. **Make characters stand out.** They are lighter or darker than the floor behind them, with a bright rim on the side facing away from the camera.
7. **Break repetition.** No two identical pieces stand side by side without a turn, a flip, damage or a different prop.

**Reserved colours:** danger red `#FF3148` is only for where an enemy is about to hit. Pale silver `#E9EEF6` belongs to Morrow. Teal `#2E7C86` belongs to the Tenant's coat. No wall, prop or reward uses any of them.

### Pass or fail

A room or character is finished only when every line is true.

| Check | How to test it |
| --- | --- |
| Belongs next to a finished game | Show a screenshot beside three from Hades. At least 4 of 5 people who know that game say the finish is on the same level |
| Nothing untextured | Turn the lights off in the engine. The painted colours alone still show form and material |
| Clear at a glance | Shrink a screenshot to 320 pixels wide. You can still find Morrow, every enemy and both exits |
| Clear without colour | In greyscale, Morrow and the enemies still stand out from the floor |
| Alive when nothing happens | In a 10 second video with no input, at least five separate things move |
| No visible repeats | Nobody can point to the same tile or prop twice within 5 seconds |

## The Threshold

**Feeling:** quiet and cold, with one warm thing in it. This is the realm of a dead god of death, and it is peaceful.

**Colours:** `#0B0D12` night, `#1B1E27` black dust, `#363C4B` stone, `#B9C3D6` silver, `#E9EEF6` light. Orange `#F2A65A` appears only in the still pool.

| Part | Art direction |
| --- | --- |
| Ground | Fine black dust in soft drifts, with thin silver lines where the wind has combed it. Footprints fill in after 6 seconds |
| Road | Slabs worn hollow in the middle by feet. Names are scratched into the stones, too faint to read until the player comes close |
| Backdrop | Dark hills shaped like a sleeping body, with ribs as cliffs. Something huge crosses the horizon slowly and is never explained |
| Still pool | Black water in a ring of rounded stones. It reflects a lit window, not the sky. The reflection moves although the water does not |
| Hill of bones | Morrow's own bones from past deaths. One skull faces the road |
| Gate | Two leaning stones with a tear of silver light between them. The edges of the tear flicker like torn paper |
| Shades | Drawn in loose ink lines that are redrawn a few times a second. Lines tighten and sharpen when a shade remembers its name |
| Light | Cool silver from high on the left. The pool throws warm light 4 m around it |
| Movement | Silver rain, drifting dust, ripples, shades walking, the gate flickering, cloth moving in the wind |
| Sound | Low wind, one distant bell, a kettle and quiet voices near the pool |

## The first realm

**Feeling:** a workshop abandoned in the middle of a job. A practical god carved its people out of stone here, and nobody finished them.

**Colours:** `#0E1413` dark, `#22302D` shadow, `#3F554E` stone, `#7C9488` light stone, `#5FBF9A` jade veins, `#FFB454` lamps.

| Part | Art direction |
| --- | --- |
| Floor | Slabs 1.5 to 3 m wide in uneven sizes, with chisel marks and rubbed edges. Stone dust gathers in corners, and jade shows in a few cracks |
| Walls | Cut from solid rock. Half-carved figures lean out of them: a shoulder, a knee, a face without eyes |
| Tall blocks | Raw stone with the carver's guide lines still painted on. Chips lie around the base |
| Low blocks | Workbenches with chisels, rope, wedges and stone hands waiting for bodies |
| Landmarks | One in each room: a colossal unfinished hand (Forge), a line of kneeling statues (Hall), a cracked giant face (Quarry), a ring of masks (Court), a long rack of stone arms (Gallery), a broken gate figure (Narrows) |
| Traps | Rows of old chisels under a grate. Rust and scratches warn the player before they rise |
| Doors | Heavy lintels with a carved symbol for the reward. Light spills out onto the floor when they open |
| Near edge | Dark rocks, chains and tools close to the camera, out of focus, covering 5% to 10% of the screen |
| Light | Warm oil lamps against cool green shadow. Every room has one dark corner |
| Movement | Lamp flames, falling dust, swinging chains, a slow pulse in the jade, statues that turned slightly while nobody looked |
| Sound | Dripping water, distant hammering that stops when a fight starts, stone creaking |

## The Tenant's home

**Feeling:** warm, ordinary and wrong. It is the nicest place in the game, and the player has come to destroy it.

**Colours:** `#1D1714` dark, `#4A3428` wood, `#8A6246` light wood, `#C9A36B` lamplight, `#7C8FA8` night outside. The coat is the only teal.

| Part | Art direction |
| --- | --- |
| Floor | Old boards, darker near the stove and pale where chairs have scraped. A round, faded rug marks the fighting space |
| Walls | Patterned paper gone yellow, with paler rectangles where pictures used to hang |
| Kitchen | A pot on the stove, chipped cups and a cloth over a rail. Steam rises until the fight starts |
| Table | Set for two: the Tenant and Morrow's father. One chair is pushed back, as if someone has just stood up |
| Door frame | Pencil marks of a child's height. The marks stop at one age, then start again in different handwriting |
| Coat hook | Empty. This is where the coat would hang |
| Windows | A crowded city at night in cold blue, with rain running down the glass |
| Light | One hanging lamp over the table. It swings after heavy hits, and all the shadows swing with it |
| The Tenant's shadow | It doesn't match its body. It has too many arms, and it moves a moment late |
| Second stage | Plates, chairs and the lamp break. Paper peels to show dark stone behind it, so the room starts to look like the first realm |
| Sound | A clock, a kettle, neighbours through the wall. All of it stops when the Tenant first gets hurt |

## The characters

At 1080p, a person in this game is only about 135 pixels tall. A detail smaller than 2 cm disappears. Spend the work on outline, pose and large areas of light and dark, and save fine detail for the portraits.

### Morrow

- **Shape:** lean and slightly bent forward, like someone walking into wind. About six heads tall, with hands and sword a little too big, so attacks stay readable.
- **Clothes:** layers of pale grey under torn strips of burial linen at the waist, wrists and neck. The strips trail behind every move.
- **What's missing:** a coat. Their arms are bare, and everyone else in the game is dressed for the cold.
- **Scars:** a thin line of silver light. Clean Cut crosses the chest, Ragged runs down one arm, and Broken Bone wraps a leg. The current scar glows and old ones fade.
- **Sword:** 1.4 m long, dark metal with one bright edge. The edge gets brighter as Morrow's health drops.
- **Movement:** restless. They shift their weight, roll a shoulder and look at the nearest door.

### The enemies

| Enemy | Shape from above | Look | Warning before it attacks | Death |
| --- | --- | --- | --- | --- |
| Shielded soldier | A tall block with a wide flat front | Carved stone with one side left rough. A blank face, and a shield made from a door | Jade light runs up the sword arm. The shield swings aside | Cracks, then falls into blocks and dust |
| Crawler | Low, wide and flat, with six thin legs | Bone-white, blind and smooth-headed, with deep ear slits that turn towards sounds | It drops flat, and its legs fold like springs | Curls up like a dead spider |
| Tendril | A dark hook rising from a crack | Wet and black, somewhere between a root and a muscle, with fine silver hairs | It leans back and its tip opens | Whips once, then sinks into the floor |

### The Tenant

It uses Morrow's face and proportions, so the player sees themselves across the room. Everything else is different:

- **It wears the teal coat.** This is the brightest and best-kept piece of clothing in the game.
- **It looks healthier than Morrow.** It stands straight, with warm skin, combed hair and no scars.
- **It moves almost correctly.** Joints bend a little too far, and it holds still for a little too long.
- **In the second stage** it drops to its hands and leaps. The coat stays clean while the body under it stops acting like a person.

### Portraits

Morrow and the Tenant each need a painted portrait from the waist up, with four expressions. Players look at these for longer than anything else on screen. Paint them first, because the 3D models are built to match them.

## The later realms

These need only this much for now. Each gets its own art sheet when its epic starts.

| Realm | Whose body it is | Main colour and accent | What the player walks on | What moves |
| --- | --- | --- | --- | --- |
| Stormsea | A drowned god with stars for eyes | Deep teal, cold cyan lanterns | Decks of ghost ships lashed together | Decks tilt, sails tear, eyes blink under the water |
| Burned Forest | A god of the heart, with roots as veins | Charcoal, ember orange | Roots as wide as roads above ash | Embers climb the bark in time with a heartbeat |
| Moonriver Plain | A great beast, with fangs as cliffs | Indigo, white-blue river light | Silver grass and cold canyon floors | Three moons cast three shadows, and grass parts around hunters |
| Godgrave | A god of the sun, reduced to a skeleton | Bone white, deep red growth | Bleached bone plains | Cloud shadows cross the ground, and standing in the open sky burns |
| Earth | A god whose laws still hold | Wet asphalt blue, window yellow | Narrow city streets | Rain, lit windows, trains, people who don't look up |

## Who makes the art

Claude Code can build everything around the art. It can't judge whether a painting is good, and it can't sculpt a character to this standard by writing code. Pick a source for each piece:

| Source | Good for | Watch out for |
| --- | --- | --- |
| A hired artist | Morrow, the Tenant, portraits and the first finished room | Cost. Agree on the style with one paid test piece first |
| AI images, repainted by a person | Mood pictures, room paintings, portraits | Styles drift between images. Always use the same approved target picture as the reference |
| AI image-to-3D tools | Props, statues and rocks | Characters need [their own bending test](https://wavespeed.ai/blog/3d-model-access/best-ai-tools-for-3d-game-assets/), because a clean prop doesn't prove a character can move |
| Bought asset packs | Animation, sound, rubble and small props | Repaint them, or they will look like someone else's game |
| Blender with Claude | Rough 3D rooms, renders to paint over, exports | Shapes stay basic without a person sculpting them |

Before using AI or bought art, check that its licence allows a commercial game. Also check the store's rules about declaring AI-made content.

## What has to be made

This is everything the prototype needs.

| Group | Pieces |
| --- | --- |
| Target pictures | Three: Threshold, first realm, Tenant's home |
| Portraits | Morrow and the Tenant, four expressions each |
| Characters | Morrow, soldier, crawler, tendril, Tenant |
| Places | Threshold, six rooms, Tenant's home |
| Landmarks | Six, one for each room |
| Props | About 25, each with two or three versions |
| Effects | About 20 |
| Sound | About 60 sounds, three background loops, two pieces of music |

## Order of work

Don't make a little of everything. Finish one small part completely, because it proves the style, the tools and the time each piece takes.

1. **Target pictures.** Three paintings of finished rooms as the player would see them. Nothing else starts until you approve one.
2. **One finished slice.** The Forge room, Morrow, one soldier, the Attack and its effects, all at final quality.
3. **The quality check.** Run the pass or fail table on the slice. If it fails, fix the slice. Don't move on to a second room.
4. **Everything else:** the other enemies, five rooms, the Threshold and the Tenant's home.

Write down the hours each piece of the slice took. Multiply by what is left before promising anyone a date.
