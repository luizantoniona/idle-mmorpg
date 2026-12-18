# 📘 API Documentation

This document lists the HTTP endpoints exposed by the **idle‑mmorpg** server. All routes are relative to the base URL (by default `http://localhost:8080`; the port can be changed with `--port` or `IDLE_PORT`).

### ✋ Authentication
- Most endpoints require a valid session token in the `Authorization` header.
- The header format is: `X-Session <sessionId>` (e.g. `X-Session 5f5c...7a`).

## GET /status

**Description:** Checks if the server is active.

Response:
```json
{
  "message": "Server Active"
}
```
---

## POST /login

**Description:** Authenticates a user and returns a sessionId.

Request Body:
```json
{
  "username": "teste",
  "password": "1234"
}
```

Response:
```json
{
  "userID": 1,
  "username": "teste",
  "sessionID": "5f5c...7a",
  "message": "Login successful"
}
```
---

## POST /logout

**Description:** Logs out the current session.

Request Header:
```json
{
  "Authorization": "X-Session 5f5c...7a"
}
```

No Body:
```json
{
}
```

Response:
```json
{
  "message": "Logout successful"
}
```

---

## 📝 POST /sign

**Description:** Create a new user account and automatically log them in.

**Request body** *(application/json)*:
```json
{
  "username": "newplayer",
  "password": "securepwd"
}
```

**Responses:**
- *201 Created* with session details on success.
- *400 Bad Request* when required fields are missing or empty.
- *409 Conflict* if the username already exists.

**Success Example**:
```json
{
  "userID": 5,
  "username": "newplayer",
  "sessionID": "fa3d...01",
  "message": "User created successfully"
}
```

---

## 🧱 POST /character/create

**Description:** Create a new character for the authenticated user.

**Request headers:**
```json
{
  "Authorization": "X-Session 5f5c...7a"
}
```

**Request body** *(application/json)*:
```json
{
  "name": "Character Name",
  "appearance": {
    "body": "slim",
    "skinTone": "fair",
    "hair": "short",
    "hairColor": "black"
  }
}
```

`appearance` is optional, and so is each of its fields: a missing field gets the
first option of the catalog (see `GET /appearance`). Values are catalog ids, never
free colors.

**Success Response** *(201 Created)*:
```json
{
  "message": "Character created",
  "idCharacter": 42
}
```

Errors:
- *400 Bad Request* if the payload is malformed, missing `name`, or has an
  `appearance` that is not an object or uses an id outside the catalog.
- *401 Unauthorized* when the session is invalid.
- *500 Internal Server Error* on unexpected failures.

---

## 🎨 GET /appearance

**Description:** Returns the catalog of appearance options a character can be
created with. The first option of each field is the default.

**Request headers:**
```json
{
  "Authorization": "X-Session 5f5c...7a"
}
```

**Success Response** *(200 OK)*:
```json
{
  "body": [ { "id": "slim", "name": "Slim" } ],
  "skinTone": [ { "id": "fair", "name": "Fair", "color": "#f3d9c2" } ],
  "hair": [ { "id": "short", "name": "Short" } ],
  "hairColor": [ { "id": "black", "name": "Black", "color": "#1f1b1c" } ]
}
```

`color` (`#rrggbb`) is present only on the palette fields (`skinTone`, `hairColor`).

Errors: *401 Unauthorized* when the session is invalid.

---

## 🪙 GET /currencies

**Description:** Returns the currencies of the server, to show an amount of money
(the `CHARACTER_WALLET` message carries the balances by currency `type`). A currency
is identified by its `type`, and there is at most one per type. `CURRENCY_BASE` is the
currency in which item prices are written; the other type is `CURRENCY_PREMIUM`.

**Request headers:**
```json
{
  "Authorization": "X-Session 5f5c...7a"
}
```

**Success Response** *(200 OK)*:
```json
{
  "currencies": [
    { "type": "CURRENCY_BASE", "name": "Immols", "symbol": "$iMo", "icon": "icon" }
  ]
}
```

`icon` is an image id served at `GET /image/<icon>`.

Errors: *401 Unauthorized* when the session is invalid.

---

## 🗑️ POST /character/remove

**Description:** Delete one of the user's characters.

**Request headers:**
```json
{
  "Authorization": "X-Session 5f5c...7a"
}
```

**Request body** *(application/json)*:
```json
{
  "characterId": 42
}
```

**Success Response** *(200 OK)*:
```json
{
  "message": "Character removed"
}
```

Possible error codes include *400*, *401*, *403* (forbidden), and *500* as noted above.

---

## GET /characters

**Description:** Lists all characters of the logged-in user.

Request Header:
```json
{
  "Authorization": "X-Session 5f5c...7a"
}
```

No Body:
```json
{
}
```

Response:
```json
[
  {
    "id": 1,
    "name": "Zeldar",
    "appearance": { "body": "slim", "skinTone": "fair", "hair": "short", "hairColor": "black" },
    ...
  }
]
```
