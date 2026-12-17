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

# 🎯 Project Goals
- ⚔️ Create a accessible idle MMORPG experience  
- 🌐 Build a scalable multiplayer backend in **C++**  
- 💬 Offer real-time interaction via **WebSocket** and web interface  

# 📦 Project Organization:

## 🛡️ [`IdleServer`](https://github.com/luizantoniona/idle-mmorpg/tree/main/IdleServer)
- **C++ Server**
  - Central game logic and state management.
  - Manages user sessions, world state, entities, and events.
  - Communicates with the client via API and WebSocket.
  - Loads static game data (items, maps, skills) at runtime from JSON files.

### 📖 **Documentation**:  
[`API`](https://github.com/luizantoniona/idle-mmorpg/tree/main/documentation/API.md) – API requests documentation.  
[`WebSocket`](https://github.com/luizantoniona/idle-mmorpg/tree/main/documentation/WebSocket.md) – WebSocket messages documentation.  
[`Character Event Bus`](https://github.com/luizantoniona/idle-mmorpg/tree/main/documentation/CharacterEventBus.md) – internal character event schema and payloads.  

### ⚙️ **Database**
- **For now, you need to run the schema manually.**
- **Once all tables are defined and only minor changes are needed, we will create the migration steps.**

## ⚔️ [`IdleClient`](https://github.com/luizantoniona/idle-mmorpg/tree/main/IdleClient)
- **Web Client**
  - Responsible for rendering the game UI, receiving real-time updates via WebSocket, and sending player actions to the server.
  - Built with **Angular** and **Typescript**.

### 🖼️ **Images**:  
**Login Page:**
<div align="center">
  <img src="documentation/images/01_login.png" alt="Login" height="400"/>
</div>

**Account Page:**
<p align="center">
  <img src="documentation/images/02_account.png" alt="Account" height="400"/>
</p>

**Game Page:**
<p align="center">
  <img src="documentation/images/03_game.png" alt="Game" height="400"/>
</p>

**Combat:**
<p align="center">
  <img src="documentation/images/04_combat.png" alt="Game" height="400"/>
</p>

## 🧩 [`IdleData`](https://github.com/luizantoniona/idle-mmorpg/tree/main/IdleData)
- **Data Project** – static JSON definitions consumed by the server at
  deployment.
  - Contains all game content (creatures, items, spells, skills, world stages,
    idle actions and global configuration).
  - Easily editable without recompilation; see the [module
    READMEs](IdleData/README.md) for schema details and examples.
  - Modules are split into subpackages so tooling can operate on a focused
    set of files:
    - [⚡ `Action`](IdleData/Action/README.md)
    - [🐾 `Creature`](IdleData/Creature/README.md)
    - [🗡️ `Item`](IdleData/Item/README.md)
    - [🤺 `Skill`](IdleData/Skill/README.md)
    - [🔮 `Spell`](IdleData/Spell/README.md)
    - [🗺️ `World`](IdleData/World/README.md)
    - [⚙️ `Configuration`](IdleData/Configuration/README.md)

---

# 🚀 Running
These instructions will help you set up the project locally for development and testing.

### 📋 Prerequisites
Each part of the project has its own dependencies. Make sure you have the following tools installed:
- **CMake** (version 3.16 or higher)
- **C++** compiler compatible with C++20 (e.g. GCC, Clang, MSVC)
- **Node.js** (required for running the web client)

### 🔧 Dependency management:
- The server uses **vcpkg** for C++ dependencies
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

TODO: Add server building process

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
