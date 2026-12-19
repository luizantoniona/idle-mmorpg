## ⚔️ [`IdleClient`](https://github.com/luizantoniona/idle-mmorpg/tree/main/IdleClient)
- **Web Client**
  - Responsible for rendering the game UI, receiving real-time updates via WebSocket, and sending player updates to the server.
  - Built with **Angular** and **Typescript**.

### 📖 **Documentation**:  
Refer to the root `Documentation/` folder for the HTTP API and WebSocket protocol:
- [`API.md`](../Documentation/API.md)
- [`WebSocket.MD`](../Documentation/WebSocket.MD)

### **GithubPages Deploy**
Use the scripts in package.json with npm
```
npm run build:prod
npm run deploy
```