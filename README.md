# Phantom Sports — AI Sandbox

Describe a scenario in your own words. The AI converts it into immediate game changes and ongoing rules. Feedback explains the interpretation and any approximation. Existing offline commands remain available.

## Start on a computer

1. Install Node.js 22 or newer from https://nodejs.org/ if needed. No npm packages are required.
2. Extract this entire folder. Copy `.env.example` to a file named `.env` in the same folder.
3. Create an OpenAI API key at https://platform.openai.com/api-keys and paste it after `OPENAI_API_KEY=` in `.env`. API usage may have a separate cost. Never paste the key into the HTML, the game password box, or a chat message.
4. Open a terminal in this folder and run `node --env-file=.env server.mjs`.
5. Open http://127.0.0.1:8787 in your browser. Start a game, open **AI sandbox**, select the game/team/player, and type your scenario. You can use **Check connection** under **AI connection**.

The updated standalone HTML has the interface, but online AI commands require this running server and a configured API key. No AI connection has been activated for you. The default model is `gpt-4.1`; change OPENAI_MODEL if your API project uses another model supporting Responses structured outputs.

## Use it on your iPhone

On your computer, set `HOST=0.0.0.0` and choose a nonempty `SANDBOX_PASSWORD` in `.env`, then restart the server. Connect the phone and computer to the same trusted Wi-Fi. In Safari, open `http://YOUR-COMPUTER-LOCAL-IP:8787` (for example, your computer's Wi-Fi IPv4 address), then enter that sandbox password under **AI connection**. Keep the computer/server running. This package is a local server, not a public hosted website; do not expose this plain-HTTP development server to the public internet.

## Keep existing games

On the original game, export your season backup. Open the server version and import that backup. Browser storage is separate for different addresses. Keep the backup until your games appear. Sandbox rules and history are included in subsequent saves and exports.

## Ideas

- “For the next five simulated minutes, make home-team three-pointers worth ten points.”
- “Give the away team a 15-point comeback bonus the first time they fall 30 points behind.”
- “Injure this player for two simulated minutes, then let them return.”
- “Every 60 seconds, flip a coin and award the home team either 0 or 7 points. Stop after five awards.”
- “Remove the double-points rule, give home 20 points, and finish the game.”
- “Make this player score a three on each of our next three possessions.”
- “Pretend the court has low gravity; model that by raising both teams’ offense and making all baskets worth double.”

## Controls and behavior

- AI requests pause only the selected game while the plan is generated. Success resumes it in its prior pause state unless your scenario explicitly changes that state. Cancel and failures leave the game unchanged and restore that pause state.
- Rules run locally after creation, without an API call for every play. You can disable or remove each rule. Expired rules remain listed so you can see what happened.
- **Undo last AI scenario & rewind** restores the selected game to just before its latest AI request and pauses it. This also rewinds any plays since that request. One undo snapshot per game is available during the current page session; snapshots do not survive reloads.
- Feedback and intervention history describe actual changes. An invalid plan is rejected atomically, without partial changes. A rule that later fails is disabled and its error appears in the rule list and play-by-play.
- Scores, score history, player availability, ratings, possession, timers, supported counters, and custom variables can be changed. AI can compose conditions, calculations, random effects, one-time rules, durations and recurring events.
- This is open-ended language interpretation, not literally infinite capabilities: the existing engine cannot create new 3D physics or animations. The AI must explain approximations or say when an instruction cannot be represented. Structural validity and resource limits protect saved games. Provider refusals or API errors are displayed; they do not apply game changes.
- Direct score adjustments are exact and bypass scoring multipliers. Ongoing score rules modify ordinary simulation scoring; effects created inside a rule do not recursively trigger more scoring rules.

## Privacy and API behavior

Your command, selected player/team, and current fictional game context are sent to OpenAI through the server. The key stays on the server. The Responses request uses `store:false`; this does not promise that no provider retention applies. Server access passwords stay in the current page and are not saved in game backups. API errors never return your key to the browser.

API implementation reference: https://developers.openai.com/api/reference/resources/responses/methods/create

## Validation

Run `node test.mjs`. Tests cover all six sports, scoring rules, persistence, periodic events, expiration, injury/healing, atomic rollback, authentication, and a mocked Responses API interaction. A real provider call still requires your API key and billing/access. No paid live API call was made during development.
