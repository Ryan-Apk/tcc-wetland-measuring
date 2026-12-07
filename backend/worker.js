// Wrangler entry only. 'cloudflare:node' resolves inside workerd, not plain node,
// so it stays out of index.js and `npm run dev` can use node --watch.
import {httpServerHandler} from 'cloudflare:node';
import {PORT} from './index.js';

export default httpServerHandler({port: PORT});
