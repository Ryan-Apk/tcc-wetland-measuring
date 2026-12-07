// Plain console logging. Inside a Worker, console output is what Cloudflare Workers Logs captures;
// logging an object (not a string) makes each field searchable in the dashboard.
// Same call shape as pino: log.info(obj, msg) or log.info(msg).

const LEVELS = {debug: 10, info: 20, warn: 30, error: 40, silent: Infinity};
const MIN = LEVELS[process.env.LOG_LEVEL] ?? LEVELS.info;
const SENSITIVE = /password|token|secret|authorization|cookie/i;

// Censors sensitive keys at any depth and turns Errors (which JSON drops) into plain objects.
export const clean = (obj) => JSON.parse(JSON.stringify(obj, (key, value) => {
    if (key && SENSITIVE.test(key)) return '[REDACTED]';
    if (value instanceof Error) return {name: value.name, message: value.message, stack: value.stack, ...value};
    return value;
}));

function make(base) {
    const write = (level) => (obj, msg) => {
        if (LEVELS[level] < MIN) return;
        if (typeof obj === 'string') [obj, msg] = [{}, obj];
        console[level]({level: level.toUpperCase(), time: new Date().toISOString(), ...base, ...clean(obj), msg});
    };
    return {
        debug: write('debug'),
        info: write('info'),
        warn: write('warn'),
        error: write('error'),
        child: (extra) => make({...base, ...extra}),
    };
}

export const logger = make({});
