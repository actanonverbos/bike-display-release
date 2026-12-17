const fs = require('node:fs');
const path = require('node:path');
const vm = require('node:vm');
const assert = require('node:assert/strict');
const test = require('node:test');

function controller() {
  const nodes = new Map(), commands = [];
  const element = id => {
    if (!nodes.has(id)) nodes.set(id, {
      value: '', textContent: '', children: [], valid: true,
      replaceChildren(...children) { this.children = children; },
      reportValidity() { return this.valid; }
    });
    return nodes.get(id);
  };
  const document = { getElementById: element, activeElement: null };
  const context = vm.createContext({ document, commands, TextEncoder, TextDecoder,
    URL, URLSearchParams, atob, navigator: {},
    Option: function(text, value) { this.text = text; this.value = value; }
  });
  vm.runInContext(fs.readFileSync(path.join(__dirname, '../laptop-controller/controller.js'), 'utf8'), context);
  vm.runInContext('writer = {write: async bytes => commands.push(new TextDecoder().decode(bytes).trim())};', context);
  return { element, commands, document,
    state: state => vm.runInContext(`syncState(${JSON.stringify('STATE ' + state)});`, context) };
}

test('layout and pattern choices exactly match the firmware catalog', () => {
  const ui = controller();
  const source = fs.readFileSync(path.join(__dirname, '../firmware/ES3C40PLvglGauge/design_catalog.h'), 'utf8');
  for (const kind of ['layout', 'pattern']) {
    const body = source.match(new RegExp(kind + 'Id\\([\\s\\S]*?names\\[\\] = \\{([\\s\\S]*?)\\}'))[1];
    const expected = body.match(/"[^"]+"/g).map(s => JSON.parse(s));
    assert.deepEqual(ui.element(kind).children.map(o => o.value), expected);
  }
});

test('every selectable value sends its corresponding firmware command', async () => {
  const ui = controller();
  for (const id of ['layout','pattern','theme','animation','warning','logo']) {
    for (const option of ui.element(id).children) {
      ui.element(id).value = option.value;
      await ui.element(id).onchange();
      assert.equal(ui.commands.at(-1), id.toUpperCase() + ' ' + option.value);
    }
  }
  for (const [id, value] of [['page','SETTINGS'],['demo','0'],['background','OFF'],
                           ['sweepspeed','FAST'],['rpm','12000'],['speed','240'],
                           ['brightness','65'],['bglevel','40']]) {
    ui.element(id).value = value;
    await ui.element(id).onchange();
    assert.equal(ui.commands.at(-1), id.toUpperCase() + ' ' + value);
  }
});

test('startup hold/exit, replay and RPM validation remain distinct', async () => {
  const ui = controller();
  ui.state('page=DASH startup_hold=0 rpm_max=20000');
  assert.equal(ui.element('rpm').max, 20000);
  await ui.element('startupHold').onclick();
  ui.state('page=STARTUP startup_hold=1');
  assert.equal(ui.element('startupHold').textContent, 'Back to startup settings');
  await ui.element('startupHold').onclick();
  await ui.element('replay').onclick();
  ui.element('rpmmax').valid = false;
  await ui.element('rpmmax').onchange();
  assert.deepEqual(ui.commands, ['STARTUP HOLD', 'STARTUP EXIT', 'REPLAY']);
});

test('incoming state does not overwrite a control being edited', () => {
  const ui = controller();
  ui.element('brightness').value = '72';
  ui.document.activeElement = ui.element('brightness');
  ui.state('brightness=85 bg_level=40 startup_hold=1');
  assert.equal(ui.element('brightness').value, '72');
  assert.equal(ui.element('bglevel').value, '40');
  assert.equal(ui.element('visibility').value, '40');
});

test('shared design import applies supported choices; bad input sends nothing', async () => {
  const ui = controller();
  ui.element('designLink').value = 'invalid';
  await ui.element('applyDesign').onclick();
  assert.equal(ui.commands.length, 0);
  const config = { version:1, screen:'vector-hud', bootStyle:'grid', theme:'ice',
    keepBackground:true, backgroundOpacity:.25, warningColor:'#ff5148',
    animationColor:'original', startupColor:'#ffffff' };
  ui.element('designLink').value = 'https://example.test/design#design=' +
    Buffer.from(JSON.stringify(config)).toString('base64url');
  await ui.element('applyDesign').onclick();
  assert.deepEqual(ui.commands, ['LAYOUT vector-hud','PATTERN grid','THEME ice',
    'WARNING RED','ANIMATION AUTO','LOGO WHITE','BACKGROUND 1','BGLEVEL 25','PAGE DASH']);
});
