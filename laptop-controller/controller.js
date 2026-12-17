const $ = id => document.getElementById(id);
const layouts = ['race-bar','road-focus','apex-dial','ramp-tacho','twin-sweep','stereo-strip','tach','dial','graph','telemetry','matrix-speed','amber-console','vector-hud'];
const layoutNames = ['Race Bar','Road Focus','Apex Dial','Ramp Tacho','Twin Sweep','Stereo Strip','Performance','Dial','History','Overview','Matrix Speed','Amber Console','Vector HUD'];
const patterns = ['scan','wave','rain','stereo','scope','wordmark','core','tunnel','shield','stars','grid','radar','city','lattice','tape','vortex','cassette','laser','orbit','spark','shutter'];
const patternNames = ['Matrix','Spectrum','Code Rain','Stereo','Oscilloscope','Digital Deck','Disc Spin','Night Drive','Star Ignition','Starfield','Neon Grid','Radar','City Lights','Pulse Lattice','Tape Drift','Hyperdrive','Tape Machine','Laser Disc','Solar Orbit','Particle Drive','Digital Shutter'];
const themes = ['rally','matrix','circuit','ice','redline','mono'];
const colours = ['AUTO','RED','AMBER','PINK','BLUE','GREEN','WHITE'];
function options(id, values, names = values) {
  $(id).replaceChildren(...values.map((value, index) => new Option(names[index], value.toUpperCase())));
}
options('layout', layouts, layoutNames);
options('pattern', patterns, patternNames);
options('theme', themes, ['Rally Amber','Matrix Green','Circuit Lime','Ice Blue','Redline','Mono']);
for (const id of ['animation','warning','logo']) options(id, colours,
  [id === 'animation' ? 'Original' : 'Match theme','Red','Amber','Pink','Blue','Green','White']);
let port, writer, reader, reading = false, startupHeld = false, queue = Promise.resolve();
function send(command) {
  if (!writer) { $('status').textContent = 'Connect the gauge first.'; return Promise.resolve(); }
  queue = queue.then(() => writer.write(new TextEncoder().encode(command + '\n')))
    .catch(error => { $('status').textContent = error.message; });
  return queue;
}
$('connect').onclick = async () => {
  try {
    if (writer) return;
    if (!navigator.serial) throw Error('Open this controller in a browser with Web Serial support.');
    port = await navigator.serial.requestPort();
    await port.open({baudRate:115200});
    writer = port.writable.getWriter(); reading = true;
    $('connection').textContent = 'Connected'; $('connect').textContent = 'Gauge connected';
    void readLoop(); await send('STATUS');
  } catch (error) { $('status').textContent = error.message; }
};
function syncState(line) {
  $('status').textContent = line;
  const state = Object.fromEntries(line.slice(6).split(' ').map(part => part.split('=')));
  for (const id of ['layout','theme','pattern','animation','warning','logo','demo']) {
    if (document.activeElement !== $(id) && state[id]) $(id).value = state[id];
  }
  if (state.page) $('page').value = state.page;
  startupHeld = state.startup_hold === '1';
  $('startupHold').textContent = startupHeld ? 'Back to startup settings' : 'Hold startup';
  $('background').value = state.background === '1' ? 'ON' : 'OFF';
  $('sweepspeed').value = state.sweep;
  for (const [id,key,suffix] of [['rpm','rpm',''],['speed','speed',' km/h'],['brightness','brightness','%'],['bglevel','bg_level','%']]) {
    if (document.activeElement === $(id)) continue;
    $(id).value = state[key]; $(id+'Value').textContent = state[key]+suffix;
  }
  if (state.rpm_max && document.activeElement !== $('rpmmax')) $('rpmmax').value = state.rpm_max;
  $('rpm').max = Math.max(12000, Number(state.rpm_max) || 9000);
  $('visibility').value = ['12','25','40'].includes(state.bg_level) ? state.bg_level : 'custom';
}
async function readLoop() {
  reader = port.readable.getReader(); let pending = '';
  const decoder = new TextDecoder();
  try {
    while (reading) {
      const {value,done} = await reader.read(); if (done) break;
      pending += decoder.decode(value,{stream:true});
      const lines = pending.split(/\r?\n/); pending = lines.pop();
      for (const line of lines) {
        if (line.startsWith('STATE ')) syncState(line);
        else if (line.startsWith('ERROR')) $('status').textContent = line;
      }
    }
  } catch (error) { $('status').textContent = error.message; }
  finally {
    reader.releaseLock(); writer?.releaseLock(); writer = null; reading = false;
    try { await port.close(); } catch { /* Device may have been unplugged. */ }
    $('connection').textContent = 'Disconnected'; $('connect').textContent = 'Connect gauge over USB';
  }
}
for (const id of ['page','demo','theme','layout','pattern','animation','warning','logo','background','sweepspeed']) {
  $(id).onchange = () => send(id.toUpperCase() + ' ' + $(id).value);
}
$('rpmmax').onchange = () => {
  if ($('rpmmax').reportValidity()) send('RPMMAX ' + $('rpmmax').value);
};
$('replay').onclick = () => send('REPLAY');
$('startupHold').onclick = () => send(startupHeld ? 'STARTUP EXIT' : 'STARTUP HOLD');
$('visibility').onchange = () => {
  if ($('visibility').value !== 'custom') send('BGLEVEL ' + $('visibility').value);
};
for (const [id,command,suffix] of [['rpm','RPM',''],['speed','SPEED',' km/h'],['brightness','BRIGHTNESS','%'],['bglevel','BGLEVEL','%']]) {
  $(id).oninput = () => { $(id+'Value').textContent = $(id).value+suffix; };
  $(id).onchange = () => send(command+' '+$(id).value);
}
$('applyDesign').onclick = async () => {
  try {
    if (!writer) throw Error('Connect the gauge first.');
    const hash = new URL($('designLink').value).hash;
    const encoded = new URLSearchParams(hash.slice(1)).get('design');
    if (!encoded || encoded.length > 150000) throw Error('Paste a shared /design link with its design settings.');
    const config = JSON.parse(new TextDecoder().decode(Uint8Array.from(atob(encoded.replaceAll('-','+').replaceAll('_','/')), c => c.charCodeAt(0))));
    if (config.version !== 1 || !layouts.includes(config.screen) || !patterns.includes(config.bootStyle) || !themes.includes(config.theme)) throw Error('This design contains an unsupported layout, pattern or version.');
    if (typeof config.keepBackground !== 'boolean' || ![.12,.25,.4].includes(config.backgroundOpacity)) throw Error('Invalid background settings.');
    const palette = {'auto':'AUTO','theme':'AUTO','original':'AUTO','#ff5148':'RED','#ffb21c':'AMBER','#ff4d7a':'PINK','#61d7ff':'BLUE','#36ec7d':'GREEN','#ffffff':'WHITE'};
    if (![config.warningColor,config.animationColor,config.startupColor].every(c => Object.hasOwn(palette,c))) throw Error('Unsupported colour choice.');
    const commands = ['LAYOUT '+config.screen,'PATTERN '+config.bootStyle,'THEME '+config.theme,
      'WARNING '+palette[config.warningColor],'ANIMATION '+palette[config.animationColor],
      'LOGO '+(config.startupColor === 'original' ? 'RED' : palette[config.startupColor]),
      'BACKGROUND '+Number(config.keepBackground),'BGLEVEL '+Math.round(config.backgroundOpacity*100)];
    for (const command of commands) await send(command);
    await send('PAGE DASH');
  } catch (error) { $('status').textContent = error.message; }
};
