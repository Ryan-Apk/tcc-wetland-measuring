import express from 'express';
import cors from 'cors';
import {logger} from './tools/logger.js';
import pinoHttp from 'pino-http';
import crypto from 'node:crypto';

const app = express();
export const PORT = process.env.PORT || 3001;

// Pino logger first, so req.log exists for every later middleware (incl. body-parse errors)
app.use(
    pinoHttp({
        logger,
        genReqId: (req, res) => {
            const existingId = req.headers['x-request-id'];
            if (existingId) return existingId;
            const id = crypto.randomUUID();
            res.setHeader('X-Request-Id', id);
            return id;
        },
        customLogLevel: (req, res, err) => {
            if (res.statusCode >= 500 || err) return 'error';
            if (res.statusCode >= 400) return 'warn';
            return 'info';
        },
        autoLogging: {
            ignore: (req) => req.url === '/health' || req.url === '/ready',
        },
        serializers: {
            req: (req) => ({
                id: req.id,
                method: req.method,
                url: req.url,
                remoteAddress: req.remoteAddress,
            }),
            res: (res) => ({
                statusCode: res.statusCode,
            }),
        },
    })
);

// Middleware
app.use(cors());
app.use(express.json());

// Basic GET route
app.get('/v1/api/', (req, res) => {
    req.log.info({test: 'hello world'}, 'created successfully');
    res.send("Hello World!");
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
