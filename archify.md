# Architecture diagram (Archify)

The diagram at the top of the README is made with [Archify](https://github.com/tt-a1i/archify). Archify is an agent skill. You describe a system to an AI coding agent and it builds an interactive HTML diagram. It can also export a static SVG for a README.

The source of the diagram is `docs/diagrams/ignisense.architecture.json`. Edit that file to change the drawing.

## 1. Install Archify

You need Node.js 18 or newer. You also need a supported agent such as Claude Code or Cursor.

For Claude Code:

```bash
npx -y skills@latest add https://archify.si --skill archify --skill archify-pr --agent claude-code --global --copy --yes
```

For Cursor swap `--agent claude-code` for `--agent cursor`. Drop `--global` to install for this project only.

Check the install:

```bash
node <installed-path>/bin/archify.mjs doctor
```

`<installed-path>` is the folder the installer prints for `archify`.

## 2. Ask your agent for a change

Open this repo in your agent and type a request in plain words:

```text
Use archify to update docs/diagrams/ignisense.architecture.json.
Add the battery voltage to the back module packet and re-export the README SVGs.
```

## 3. Rebuild by hand

Run these from the repo root:

```bash
ARCHIFY=<installed-path>/bin

node $ARCHIFY/archify.mjs finalize architecture \
  docs/diagrams/ignisense.architecture.json \
  docs/diagrams/ignisense-architecture.html \
  --quality showcase --json

node $ARCHIFY/export-svg.mjs docs/diagrams/ignisense-architecture.html docs/diagrams/ignisense-architecture-light.svg light
node $ARCHIFY/export-svg.mjs docs/diagrams/ignisense-architecture.html docs/diagrams/ignisense-architecture-dark.svg dark
```

`finalize` checks the JSON and builds the HTML. It also tests the page in a real browser. The SVG export needs Chrome or Chromium.

`export-svg` stops if the SVG file already exists. Delete the old SVG first.

## 4. Optional: diagram for each pull request

The `archify-pr` skill comes with the install. It offers a change diagram when a pull request has a real code change. Add `[archify pr: on-demand]` to your agent rules file to turn the offer off.

## Ideas for more diagrams

```text
Use archify to draw a sequence diagram of one LoRa packet from the wearable to the dashboard.
Use archify to draw a lifecycle diagram of the motion alert: NORMAL to POSSIBLE FALL to PRE-ALERT to ALARM.
Use archify Code Analysis on base-station/ to show module coupling.
```
