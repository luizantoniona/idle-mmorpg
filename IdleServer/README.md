## 🛡️ [`IdleServer`](https://github.com/luizantoniona/idle-mmorpg/tree/main/IdleServer)
- **C++ Server**
  - Central game logic and state management.
  - Manages user sessions, world state, entities, and events.
  - Communicates with the client via API and WebSocket.
  - Loads static game data (items, maps, skills) at runtime from JSON files.

Base URL: http://localhost:8080 (default; change it with `--port <number>` or the `IDLE_PORT` environment variable)

### 📖 **Documentation**:  
[`API`](https://github.com/luizantoniona/idle-mmorpg/tree/main/documentation/API.md) – API requests documentation.  
[`WebSocket`](https://github.com/luizantoniona/idle-mmorpg/tree/main/documentation/WebSocket.md) – WebSocket messages documentation.  
[`Character Event Bus`](https://github.com/luizantoniona/idle-mmorpg/tree/main/documentation/CharacterEventBus.md) – internal event payload definitions used by the character instance.  
