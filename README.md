# 🛡️🧙 iMMO — Idle-MMORPG

<p align="center">
  <img src="IdleData/Configuration/logo/logo.png" alt="iMMO Logo" height="300"/>
</p>

# 💡 Motivation
I got tired of playing idle MMORPGs that are abandoned by developers, filled with aggressive monetization, and lacking meaningful updates or player interaction.  
iMMO was born from the desire to build something better: a idle-friendly game with constant progression, active features, and no paywalls — focused on fun, accessibility, and long-term evolution.

# 👥 People
This project was envisioned, created, and is maintained by:  
- **[Luiz Antonio Nicolau Anghinoni](https://github.com/luizantoniona)**

# 📄 License
Released under the [MIT License with Attribution](LICENSE): you can use, modify and distribute the code, the game data
and the artwork freely, as long as you credit this project and link to its repository,
<https://github.com/luizantoniona/idle-mmorpg>, where your users or readers can see it (in the credits or about page of
a game or site, or in the README of a derived source tree). This also applies if you only take the art or the data.

# 🎯 Project Goals
- ⚔️ Create a accessible idle MMORPG experience  
- 🌐 Build a scalable multiplayer backend in **C++**  
- 💬 Offer real-time interaction via **WebSocket** and web interface  

# 🎮 The game
There is no walking around a map. The world is a graph of **hubs** (villages and places linked by routes); a character
stands in one hub at a time and plays it through the hotspots of its scene.

- ⏳ **Idle actions** – train, mine, cut wood, fish and gather herbs; progress keeps going while you are away.
- 🗺️ **Stages and travel** – each hub has stages with objectives (defeat creatures, ...). Finishing them unlocks the next
  stage and, across hubs, new places on the world map, which shows what you have completed.
- ⚔️ **Automatic combat** – parties fight creatures in rooms, by cooldown; you only choose the room, cast spells and
  decide whether to repeat.
- 🌳 **Skills and skill trees** – every skill levels up by use and its points are spent in a tree of bonuses and spells.
- 🧙 **Spells and equipment** – spells are learned in the skill trees and need an item of their skill line equipped.
- 🪙 **Economy** – merchants sell and buy items in the base currency, with their own treasury.
- 💇 **Look** – the character is built from layers (face, ears, nose, eyes, mouth, hair, beard, body) with colors chosen
  at creation; the barber changes hair and beard later, for a price.

The server is the authority: the client only draws and sends what the player asks for.

# 📦 Project Organization:

## 🛡️ [`IdleServer`](https://github.com/luizantoniona/idle-mmorpg/tree/main/IdleServer)
- **C++ Server**
  - Central game logic and state management.
  - Manages user sessions, world state, entities, and events.
  - Communicates with the client via API and WebSocket.
  - Loads static game data (items, creatures, skills, hubs, the character appearance catalog...) and its art at startup from JSON and SVG files.

### 📖 **Documentation**:  
[`API`](https://github.com/luizantoniona/idle-mmorpg/tree/main/Documentation/API.md) – API requests documentation.  
[`WebSocket`](https://github.com/luizantoniona/idle-mmorpg/tree/main/Documentation/WebSocket.MD) – WebSocket messages documentation.  
[`Character Event Bus`](https://github.com/luizantoniona/idle-mmorpg/tree/main/Documentation/CharacterEventBus.md) – internal character event schema and payloads.  

### ⚙️ **Database**
- **SQLite.** The server creates the database file (`Database/server_data`) and applies [`Database/schema.sql`](Database/schema.sql) on every start (every table is `CREATE TABLE IF NOT EXISTS`), so a new database needs no manual step. The database file is not versioned.
- **There are no migrations yet.** A new table is created in an existing database, but a new or changed column of an existing table is not: delete the database file and let the server create it again (this erases the characters). Migrations will come once the tables settle.

## ⚔️ [`IdleClient`](https://github.com/luizantoniona/idle-mmorpg/tree/main/IdleClient)
- **Web Client**
  - Responsible for rendering the game UI, receiving real-time updates via WebSocket, and sending player actions to the server.
  - Built with **Angular** and **Typescript**.
  - Draws the world and the character from the art the server serves (`/image/{id}`), so new content does not need a client change.

## 🧩 [`IdleData`](https://github.com/luizantoniona/idle-mmorpg/tree/main/IdleData)
- **Data Project** – static JSON definitions consumed by the server at
  deployment.
  - Contains all game content (creatures, items, spells, skills, world hubs and stages,
    idle actions, character appearance and global configuration) and its SVG art.
  - Easily editable without recompilation; see the [module
    READMEs](IdleData/README.md) for schema details and examples.
  - Modules are split into subpackages so tooling can operate on a focused
    set of files:
    - [🎨 `Appearance`](IdleData/Appearance/README.md)
    - [⚡ `Action`](IdleData/Action/README.md)
    - [🐾 `Creature`](IdleData/Creature/README.md)
    - [🗡️ `Item`](IdleData/Item/README.md)
    - [🤺 `Skill`](IdleData/Skill/README.md)
    - [🗺️ `World`](IdleData/World/README.md)
    - [⚙️ `Configuration`](IdleData/Configuration/README.md)

---

# 🚀 Running
These instructions will help you set up the project locally for development and testing.

### 📋 Prerequisites
Each part of the project has its own dependencies. Make sure you have the following tools installed:
- **CMake** (version 3.16 or higher)
- **C++** compiler compatible with C++17 (e.g. GCC, Clang, MSVC)
- **vcpkg**, with the `VCPKG_ROOT` environment variable pointing to it
- **Node.js** (required for running the web client)

### 🔧 Dependency management:
- The server uses **vcpkg** for C++ dependencies (`drogon`, `jsoncpp` and `sqlite3`, declared in [`IdleServer/vcpkg.json`](IdleServer/vcpkg.json))
- The client uses package.json (via **npm**)

## 📁 Clone the Repository
```bash
git clone https://github.com/luizantoniona/idle-mmorpg.git
cd idle-mmorpg
```

## 🖥️ Running the Server (C++)
1 - Navigate to the server directory:
```bash
cd ./IdleServer
```

2 - Configure and build with the vcpkg toolchain, in a folder inside `IdleServer/build/` (vcpkg installs the dependencies on the first configure, which takes a while):
```bash
cmake -S . -B build/debug -DCMAKE_TOOLCHAIN_FILE="$VCPKG_ROOT/scripts/buildsystems/vcpkg.cmake"
cmake --build build/debug
```
Any IDE that opens the CMake project works the same way (the project is developed in Qt Creator, although the server itself does not use Qt). Source files are collected with a glob, so run the configure step again after adding a file.

3 - Run the executable **from inside its build folder**: it looks for the world and the database by the relative paths `../../../IdleData/` and `../../../Database/`, which is why the build folder sits two levels under `IdleServer`.
```bash
cd build/debug
./IdleServer
```

### 🔌 Choosing the port
The server listens on port `8080` by default. To use another one, pass
`--port <number>` or set the `IDLE_PORT` environment variable (1–65535):

```bash
IdleServer --port 8081
```

In the web client, type the matching address on the login screen (for
example `http://127.0.0.1:8081`).

### 🌍 Choosing the world
The server loads its world (items, creatures, skills, actions, stages...) from
a folder of JSON files. By default that is `IdleData/` next to the project;
to run another world, point the server to its folder:

```bash
IdleServer --world /path/to/my-world
```

or set the `IDLE_WORLD` environment variable. The folder must follow the same
layout as [`IdleData`](IdleData/README.md). If the folder does not exist the
server stops with an error.

## 🌐 Running the Client (Web)
1 - Navigate to the client folder:
```bash
cd ./IdleClient
```

2 - Install dependencies:
```bash
npm install
```

3 - Start the development server:
```bash
npm start
```

The app is served under `/idle-mmorpg/` (the `baseHref` of the project), so open
`http://localhost:4200/idle-mmorpg/` and type the server address on the login screen.

4 - To publish, build it and serve the content of `dist/idle-client/browser/` under the same `/idle-mmorpg/` path:
```bash
npm run build
```
