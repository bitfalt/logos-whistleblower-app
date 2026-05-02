#!/usr/bin/env python3
import json,pathlib,sys
root=pathlib.Path(__file__).resolve().parents[1]; errors=[]
def js(p):
 try:return json.loads((root/p).read_text())
 except Exception as e: errors.append(f'{p}: {e}'); return {}
for p in ['metadata.json','modules/whistleblower/manifest.json','modules/whistleblower/metadata.json','modules/whistleblower/plugin_metadata.json','src/plugin/plugin_metadata.json','plugins/whistleblower_ui/manifest.json','plugins/whistleblower_ui/metadata.json']:
 if not (root/p).exists(): errors.append(f'missing {p}')
 else: js(pathlib.Path(p))
core=js(pathlib.Path('modules/whistleblower/manifest.json')); main=core.get('main',{})
for k in ['linux-amd64','linux-amd64-dev','linux-x86_64-dev']:
 if k not in main: errors.append(f'core missing main.{k}')
if set(core.get('dependencies',[]))!={'storage_module','delivery_module'}: errors.append('core dependencies mismatch')
ui=js(pathlib.Path('plugins/whistleblower_ui/manifest.json'))
if ui.get('type')!='ui_qml': errors.append('ui type must be ui_qml')
if ui.get('view')!='qml/Main.qml': errors.append('ui view mismatch')
for p in ['modules/whistleblower/variant','plugins/whistleblower_ui/variant','plugins/whistleblower_ui/qml/Main.qml','plugins/whistleblower_ui/qml/icons/whistleblower.png','src/generated/storage_module_api.h','src/generated/delivery_module_api.h']:
 if not (root/p).exists(): errors.append(f'missing {p}')
qml=(root/'plugins/whistleblower_ui/qml/Main.qml').read_text()
if 'callModuleParse' not in qml or 'logos.callModule("whistleblower"' not in qml: errors.append('QML call pattern missing')
h=(root/'src/plugin/WhistleblowerPlugin.h').read_text()
for n in ['Q_PLUGIN_METADATA','Q_INTERFACES','Q_INVOKABLE QString initialize','eventResponse']:
 if n not in h: errors.append(f'plugin header missing {n}')
if errors:
 print('FAIL'); [print(' -',e) for e in errors]; sys.exit(1)
print('PASS: manifests, QML, plugin contract, generated wrappers, and required files are present')
