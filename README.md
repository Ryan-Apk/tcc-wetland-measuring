# tcc-wetland-measuring

| Folder      | What                                   | Deploys to          |
|-------------|----------------------------------------|---------------------|
| `backend/`  | Express API (`tcc-wetland-measuring`)  | Cloudflare Worker   |
| `frontend/` | Static site (`tcc-wetland-measuring-frontend`) | Cloudflare Worker   |
| `firmware/` | ESP32 hub firmware                     | flashed by hand     |

`backend/` and `frontend/` are fully self-contained (own `package.json`, `wrangler.jsonc`,
`pnpm-workspace.yaml`); nothing outside their folder is needed.

## Pull and deploy only one app

Partial clone + sparse checkout: only the chosen folder's files are downloaded, firmware never is.

```sh
git clone --filter=blob:none --no-checkout <repo-url> wetland
cd wetland
git sparse-checkout set --no-cone /backend/    # or /frontend/
git checkout main
cd backend                                     # or frontend
pnpm install
pnpm run deploy
```

Update later with `git pull` in the same clone; the sparse filter stays in place.

## Cloudflare Workers Builds (git integration)

Create one Worker per app in the dashboard and set, under Settings > Build:

- **Root directory**: `backend` or `frontend`
- **Build watch paths**: `backend/*` or `frontend/*` (so firmware commits don't trigger deploys)
- **Deploy command**: `npx wrangler deploy`

### Example payload
This is an example payload that the hub device sends to the server.
```json
{
  "parentDevId": "gateway-001",
  "sentAt": 1796684720,
  "reads": [
    { "readAt": 1796684412, "aTemp": 27.5, "hum": 50, "pres": 1070, "lux": 169 },
    { "readAt": 1796684712, "aTemp": 27.6, "hum": 51, "pres": 1070, "lux": 172 }
  ],
  "leafReads": [
    {
      "devId": "999e",
      "reads": [
        { "readAt": 1796684412, "wTemp": 27.65 },
        { "readAt": 1796684712, "wTemp": 27.80 }
      ]
    },
    {
      "devId": "100a",
      "reads": [
        { "readAt": 1796684415, "wTemp": 22.10 },
        { "readAt": 1796684715, "wTemp": 22.15 }
      ]
    },
    {
      "devId": "402b",
      "reads": [
        { "readAt": 1796684418, "wTemp": 19.45 },
        { "readAt": 1796684718, "wTemp": 19.30 }
      ]
    }
  ]
}

```