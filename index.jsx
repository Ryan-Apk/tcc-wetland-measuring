import express from 'express';
import cors from 'cors';
import { httpServerHandler } from 'cloudflare:node'; // wrangler

const app = express();
const PORT = process.env.PORT || 3001;

// Middleware
app.use(cors());
app.use(express.json());

// Basic GET route
app.get('/api/hello', (req, res) => {
    res.json({ message: 'Hello from Express ESM!' });
});

// Basic POST route
app.post('/api/items', (req, res) => {
    const newItem = req.body;
    res.status(201).json({ received: newItem });
});

app.listen(PORT, () => {
    console.log(`API running at http://localhost:${PORT}`);
});

// needed for wrangler deployment
export default httpServerHandler({port: PORT})
