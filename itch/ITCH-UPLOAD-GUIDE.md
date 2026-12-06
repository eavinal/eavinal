# Putting Critters & Aura on itch.io

Everything you need is in this `itch/` folder:

| File | What it's for |
|---|---|
| `critters-and-aura.zip` | The game. Upload this. |
| `cover.png` | Cover image (630 × 500) |
| `screenshot-1-home.png` … `screenshot-4-no-cap-math.png` | Screenshots for the page |

The ZIP is just `index.html` from the repo. After you change the game, rebuild it with:

```
zip -j -X itch/critters-and-aura.zip index.html
```

## Step by step

1. Sign in at **itch.io** (or create a free account), then open your **Dashboard** and click **Create new project**.
2. Fill in the form:
   - **Title:** `Critters & Aura`
   - **Project URL:** `critters-and-aura`
   - **Short description or tagline:** copy it from "Tagline" below
   - **Classification:** Games
   - **Kind of project:** **HTML** (important: this is what makes it playable in the browser)
   - **Release status:** Released
3. **Pricing:** choose **No payments** to keep it simple, or **$0 or donate** to let parents tip. Donations need PayPal or Stripe set up in your itch.io payment settings.
4. **Uploads:** upload `critters-and-aura.zip` and tick **This file will be played in the browser**.
5. **Embed options**, which appear after the upload:
   - **Viewport dimensions:** `960` × `720`
   - Tick **Mobile friendly**, so it plays on phones and tablets
   - Tick **Fullscreen button**
   - Tick **Enable scrollbars**, because the 2nd grade screens are taller than the frame
6. **Details:**
   - **Description:** paste the text from "Description" below
   - **Genre:** Educational
   - **Tags:** `math`, `educational`, `kids`, `learning`, `cute`, `casual`, `quiz`, `2d`, `singleplayer`, `html5`
7. **Cover image:** upload `cover.png`. **Screenshots:** upload the four screenshot files.
8. **Community:** choose **Disabled**. The audience is kids, so you don't want strangers' comments on the page.
9. **Visibility & access:** start with **Draft**, then click **Save & view page** and play it once to check.
   - Pick **Public** to let anyone find it.
   - Or pick **Restricted**, so only people you give the link (or a password) to can play it. This is good if it's just for your family.

## Good to know

- **Progress is saved in each player's own browser.** Coins, critters and aura saved while playing the claude.ai link won't move over to itch.io, so your daughters start fresh there.
- **No ads.** itch.io doesn't run ads on game pages, and the game doesn't collect anything. Names and progress stay on the device.
- **Updating:** in your project's **Edit game** page, upload the new ZIP in place of the old one, then set the embed options again if they reset.

---

## Tagline

Two math games in one: cute hands-on math for 2nd grade, and Gen Alpha slang math for 6th grade.

## Description

**Critters & Aura** is a free math game made for two sisters: one in 2nd grade and one in 6th grade. Pick your player on the home screen.

### 🦉 Critter Quest (2nd grade)

Hands-on math with an owl buddy who cheers you on (in kid-friendly Gen Alpha slang, or regular talk if you prefer).

- **8 activities:** Ten Frames, Build It (base-ten blocks), Frog Hop (number line), Money Math, Tick Tock (telling time), Hungry Gator (greater than / less than), Skip Trail (skip counting) and Graph It (bar graphs)
- **5 levels each**, which go up when you're on a roll and down when something is tricky
- **Earn stars** to unlock 18 critters, like Rizzler Frog, Sigma Fox and GOAT Dino. Tap them in your garden and they talk!
- **Earn coins** for right answers, then spend them in the Arcade on mini-games (Balloon Pop, Bug Bonk, Critter Match), owl outfits, owl colors, new worlds and garden decorations

### 💅 No Cap Math (6th grade)

Real 6th grade math, unserious vibes.

- **8 topics:** fractions (including dividing fractions), decimals, ratios and percents, negative numbers, equations, exponents and order of operations, stats, and geometry
- **Farm aura** and rank up from NPC to Math Final Boss
- **Streaks**, an optional **Speedrun** timer, and surprise **Fanum Tax** rounds
- **"The tea"** after every question explains how to solve it, so wrong answers still teach you something

### For parents

- Free, no ads, no account needed
- Nothing is collected or sent anywhere. Names and progress are saved only in your browser on this device.
- Works on computers, tablets and phones
