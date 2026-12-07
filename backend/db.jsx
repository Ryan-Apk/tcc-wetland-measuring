/* Database access for the backend.
    Stub: keeps readings in memory until a real database is wired up.
 */

// shortcut: in-memory only, lost on restart and not shared between Worker isolates; replace with a real DB (e.g. D1) before deploying.
const readings = [];

// Stores one sensor reading and returns the stored row.
// parentDevId is null for the hub's own readings; hum, pres and lux are null for leaf readings.
export async function insertReading(reading) {
    const row = {
        id: readings.length + 1,
        receivedAt: Math.floor(Date.now() / 1000),
        devId: reading.devId,
        parentDevId: reading.parentDevId,
        sentAt: reading.sentAt,
        readAt: reading.readAt,
        temp: reading.temp,
        hum: reading.hum,
        pres: reading.pres,
        lux: reading.lux,
    };

    readings.push(row);
    return row;
}

// Returns the newest readings first, up to `count` of them.
export async function getLatestReadings(count = 10) {
    const latest = readings.slice(-count);
    latest.reverse();
    return latest;
}

// Finds one reading by its id. Returns null if there is no reading with that id.
export async function getReading(id) {
    for (const row of readings) {
        if (row.id === id) {
            return row;
        }
    }

    return null;
}
