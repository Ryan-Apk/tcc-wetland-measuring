/* This file contains all the routes for the backend ingest from
    the field devices
    Author: Ryan Bulcraig
    Date: 08/12/26
    Ingest router for API v1
 */

import express from 'express'
import {methodNotAllowed, successfulRequest, badRequest} from './tools/responses.jsx'
import { insertReading, getLatestReadings } from './db.jsx'

const router = express.Router();

// This uses a custom error method that should be reused
router.get('/ingest', methodNotAllowed('POST'));

function isNumber(value) {
    return Number.isFinite(value);
}

function isText(value) {
    return typeof value === 'string' && value !== '';
}

// POST /v1/ingest
// Payload format is documented in the README under "Example payload"
// NOTE: Server currently rejects ANY malformed data, this is put under consideration, maybe it should accept partially
// malformed but format it so that data is not repeatedly sent back and forth?
router.post('/ingest', async (req, res) => {
    // TODO handle authenticating requests before it gets here
    // TODO put all stats in here
    const body = req.body || {};

    // devices are untrusted, so collect every field that is missing or the wrong type
    // e.g. "reads[1].temp" or "leafReads[0].reads[2].readAt"
    const invalidFields = [];

    if (!isText(body.parentDevId)) {
        invalidFields.push('parentDevId');
    }
    if (!isNumber(body.sentAt)) {
        invalidFields.push('sentAt');
    }

    // the hub's own readings
    if (!Array.isArray(body.reads)) {
        invalidFields.push('reads');
    } else {
        for (let i = 0; i < body.reads.length; i++) {
            const read = body.reads[i] || {};
            for (const name of ['readAt', 'temp', 'hum', 'pres', 'lux']) {
                if (!isNumber(read[name])) {
                    invalidFields.push(`reads[${i}].${name}`);
                }
            }
        }
    }

    // readings from the leaf devices, passed on by the hub
    if (!Array.isArray(body.leafReads)) {
        invalidFields.push('leafReads');
    } else {
        for (let i = 0; i < body.leafReads.length; i++) {
            const leaf = body.leafReads[i] || {};
            if (!isText(leaf.devId)) {
                invalidFields.push(`leafReads[${i}].devId`);
            }
            if (!Array.isArray(leaf.reads)) {
                invalidFields.push(`leafReads[${i}].reads`);
                continue;
            }
            for (let j = 0; j < leaf.reads.length; j++) {
                const read = leaf.reads[j] || {};
                for (const name of ['readAt', 'temp']) {
                    if (!isNumber(read[name])) {
                        invalidFields.push(`leafReads[${i}].reads[${j}].${name}`);
                    }
                }
            }
        }
    }

    // reject the whole payload before saving anything, so a bad send never half-saves
    if (invalidFields.length > 0) {
        return badRequest(res, `Invalid or missing fields: ${invalidFields.join(', ')}`);
    }

    // send data to database, one row per reading
    // if this throws, Express passes the error to the error handler in index.js
    let savedCount = 0;

    for (const read of body.reads) {
        await insertReading({
            devId: body.parentDevId,
            parentDevId: null,
            sentAt: body.sentAt,
            readAt: read.readAt,
            temp: read.temp,
            hum: read.hum,
            pres: read.pres,
            lux: read.lux,
        });
        savedCount++;
    }

    for (const leaf of body.leafReads) {
        for (const read of leaf.reads) {
            await insertReading({
                devId: leaf.devId,
                parentDevId: body.parentDevId,
                sentAt: body.sentAt,
                readAt: read.readAt,
                temp: read.temp,
                hum: null,
                pres: null,
                lux: null,
            });
            savedCount++;
        }
    }

    // respond with status
    return successfulRequest(res, 'Readings saved', { savedCount: savedCount }, 201);
});

// POST /v1/readings
// Gets the last 10 readings
// TODO make this return more or less depending on what we need
router.get('/readings', async (req, res) => {
    const readings = await getLatestReadings(10);
    return successfulRequest(res, 'Latest readings', readings);
})

export default router;