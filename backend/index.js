import express from 'express';
import cors from 'cors';
import {logger} from './tools/logger.js';
import crypto from 'node:crypto';
import v1Router from "./v1Api.jsx"

const app = express();
export const PORT = process.env.PORT || 3001;

// Request logger first, so req.log exists for every later middleware (incl. body-parse errors)
app.use((req, res, next) => {
    req.id = req.headers['x-request-id'];
    if (!req.id) {
        req.id = crypto.randomUUID();
        res.setHeader('X-Request-Id', req.id);
    }
    req.log = logger.child({reqId: req.id});
    const start = Date.now();
    res.on('finish', () => {
        if (req.url === '/health' || req.url === '/ready') return;
        const level = res.statusCode >= 500 ? 'error' : res.statusCode >= 400 ? 'warn' : 'info';
        req.log[level]({
            req: {method: req.method, url: req.url, remoteAddress: req.ip},
            res: {statusCode: res.statusCode},
            responseTime: Date.now() - start,
        }, 'request completed');
    });
    next();
});

// Middleware
app.use(cors());
app.use(express.json());

// all v1 api routes, includes ingest and dashboard statistics
app.use('/v1', v1Router);

// Basic GET route
app.get('/health', (req, res) => {
    req.log.info({test: 'hello world'}, 'created successfully');
    res.send("Hello!");
});

// Must stay below the routes: Express only reaches error middleware registered after the thrower.
app.use((err, req, res, next) => {
    req.log.error({err}, 'Unhandled route error');
    if (res.headersSent) return next(err);
    const status = err.status || 500;
    res.status(status).json({
        error: status >= 500 ? 'Internal Server Error' : err.message,
        requestId: req.id,
    });
});


app.listen(PORT, () => {
    console.log(`API running at http://localhost:${PORT}`);
});
