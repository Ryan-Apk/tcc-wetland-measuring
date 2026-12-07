export function methodNotAllowed(allowed) {
    return function (req, res) {
        res
            .set('Allow', allowed)
            .status(405)
            .send({
                success: false,
                error: 'Method Not Allowed',
                message: `Cannot ${req.method} ${req.originalUrl}. Use ${allowed} instead.`
            });
    };
}

// Call these from inside a route: return successfulRequest(res, 'Saved', data);
export function successfulRequest(res, message, data, code=200) {
    if (data === undefined) {
        data = null;
    }

    return res
        .status(code)
        .send({
            success: true,
            message: message,
            data: data,
        });
}

export function badRequest(res, message) {
    return res
        .status(400)
        .send({
            success: false,
            error: 'Bad Request',
            message: message,
        });
}