import pino from 'pino';

export const logger = pino({
    level: process.env.LOG_LEVEL || 'info',
    formatters: {
        level: (label) => ({ level: label.toUpperCase() }),
    },
    timestamp: pino.stdTimeFunctions.isoTime,

    base: {
        // dont need these in dev
        // service: process.env.SERVICE_NAME || 'express-api',
        // version: process.env.GIT_SHA || '1.0.0',
        // env: process.env.NODE_ENV || 'development',
    },

    // removes sensitive data from the logs
    redact: {
        paths: [
            'req.headers.authorization',
            'req.headers.cookie',
            'res.headers["set-cookie"]',
            '*.password',
            '*.token',
            '*.secret',
        ],
        censor: '[REDACTED]',
    },
});
