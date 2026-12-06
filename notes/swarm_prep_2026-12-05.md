# Prepared swarm runs, 2026-12-05 (187th)

The owner asked for more swarm runs to be prepared. The 186th showed what a swarm is worth on: only first drafts (0.36 B per 1,000 units
over stuck drafts against 0.74-0.80 for part waves of never-written code). So this preparation looked for every function with no body
anywhere, grouped them into units with one owner each, and wrote the launch files. Nothing was reconstructed in this session.

## Where the first drafts are
- First survey (174th, 18 largest groups), refreshed against the 63 source files added since: of its 461 never-written functions, 376
  (115,760 B) are still never written; 72 of them are 256 B or more (103,472 B). The waves 1-5 of the 177th-179th wrote 37.
- Second survey (this session, run wf_7d414440-3af: 10 Sonnet surveyors, each followed by a Sonnet verifier told to refute it; 20 agents,
  3,528k units, 6.6 minutes): the 204 unstarted functions of 256 B or more that no survey had classed (162,201 B):
  never written 32 (35,848 B, 22.1%), draft with a difference 112 (94,029 B, 58.0%), strict SAME-SHAPE and not in the relink 32
  (15,364 B, 9.5%), not code 25 (14,784 B), broken draft 2, functional 1. The verifiers checked 92 rows: 1 changed state.
  Table `recon/notes/reports/open_ranges_survey2_2026-12-05.csv`, units `open_ranges_survey2_units_2026-12-05.md`, one report per
  list `survey2_gNN_2026-12-05.md`, script `recon/notes/workflow_survey2_2026-12-05.js`, lists from `scripts/probes/survey_split.py`.
- Not surveyed, said plainly: 1,316 unstarted functions under 256 B (74,991 B). They go with the class run that takes their neighbours.

## The runs, in the order to launch them
Every wave: workflow `starsiege-classruns`, one Sonnet `matcher` per item, cap 60 tool calls, own `SS_WORK` and swaps copy; the lead
accepts with `accept_run.py` and one `tools/check_state --full` (skill `parallel-run` section 7). One unit per class family and private
header in a wave. Mode line for each: independent first-draft units, each with its own gate = agents.

| run | what | items | never-written bytes | file |
|---|---|---|---|---|
| wave 6 | first drafts, nothing needed first | 10 | 47,304 | `recon/notes/classruns_2026-12-05_w6_args.json` |
| run H | header chain: 3 briefs one after the other, 11 requests | 3 `headers` agents | 0 by design (unlocks 2 units of wave 7, 1 of wave 8, 2 stuck drafts) | `recon/notes/workflow_headers_chain_2026-12-05.js` + `headers_chain_2026-12-05_args.json` |
| wave 7 | first drafts; projw15 and hudbw15 after run H brief ha | 10 | 36,424 | `..._w7_args.json` |
| wave 8 | first drafts; droppodw16 after run H brief hb; turretw16 partly a continuation | 5 | 11,864 | `..._w8_args.json` |
| wave 9 | second choice: a whole-only stretch and a continuation | 2 | 11,812 | `..._w9_args.json` |

- Wave 6: vehw14 (Vehicle processEvent, baseMessageEvent, baseActionEvent; 6,592 B), flyerw14 (0x43ec28, unpackUpdate; 5,048),
  hercw14 (initFromDefinition, unpackUpdate; 5,612), tankw14 (0x4316a4, unpackUpdate; 5,676), weaponw14 (0x499204, 0x499b0c; 3,568),
  projw14 (ssApplyRadiusDamage, spawnExplosion, readInitialPacket; 4,452), hudbw14 (six HudMapView functions; 4,072),
  shapevieww14 (GuiShapeView::onRender, a BACK-PORT from Tribes fearGuiShapeView.cpp; 4,904), matrenderw14 (the second matrender set,
  a BACK-PORT extension of ts_matRender.cpp; 3,696), navmw14 (Footprints::addQuad; 3,684).
- Wave 7: vehw15 (inspectRead, inspectWrite, slot 27; 6,156), flyerw15 (four functions; 4,452), hercfw15 (reset, 0x49c5b0; 1,304),
  projw15 (move, tick, terrain collision; 5,544), hudbw15 (the render group; 4,896), vrimgw15 (VehicleRenderImage render and two
  probes; 3,584), chatplugw15 (ChatPlugin::consoleCallback; 2,888), pilotsumw15 (GuiPilotSummaryCtrl; 2,244), prefpopw15
  (HudDlgPrefPopUp onAdd, slot 65; 2,340), sensorw15 (six sensor and timer helpers; 3,016).
- Wave 8: vehw16 (setTarget, fire-mask handler; 2,344), flyerw16 (file head; 1,400), turretw16 (constructor and eight functions two
  capped runs did not reach; 6,072), hudbtnw16 (HudButton::onRender; 1,280), droppodw16 (DropPod constructor; 768).
- Wave 9: vehw17 (0x468078-0x46a4fc, whole-only in effect; 5,808), flyerw17 (0x43c7d4, 0x43d068, 0x43d904; 6,004).
- Run H briefs: ha = projectile_p.h (projectile_ve.h merged, H-032, H-042), hudBase_p.h (HudMapView members), Weapon.h (the inline
  ESPluginInstance constructor, H-035, H-045); hb = dropPod_p.h (two constructors), PlayerManager.h (VehicleCreateRequestEvent inline
  constructor), waitRoomDelegate_p.h (ActiveCtrl DWORD +0x1b8); hc = the open rows H-037, H-039, H-048, H-054, H-057 (vehicle_p.h),
  H-040 (herc_p.h), H-056, H-030 (guiCompList_p.h). Never while a wave runs. The script was proven with a zero-agent dry run
  (`dry: true`); a headers run on Sonnet is still the pilot the agent definition names.

## How to launch one
1. Skill `parallel-run` section 7 "Before": both repositories clean, the full check passed, `sh tools/backup_repos.sh`.
2. The briefs live in `work/briefs` and are not kept: make the wave again, which also re-checks every unit against the tables of that moment
   (a unit whose function was written or whose hole was swapped since is REFUSED and printed):
   `.venv/bin/python -I scripts/probes/unit_wave_args.py recon/notes/wave_units_2026-12-05.json --wave 6 --date YYYY-MM-DD`
3. `Workflow({ name: "starsiege-classruns", args: <the JSON of recon/notes/classruns_<date>_w6_args.json> })`.
4. Wrap-up as in section 7 (accept_run, lib_extern_check, ONE full check, record_run, swarm_cost), then one log line with the
   headline step over the run's units.
Run H: `Workflow({ scriptPath: "recon/notes/workflow_headers_chain_2026-12-05.js", args: <headers_chain_2026-12-05_args.json> })`
(absolute path), then the lead's own `tools/check_state --full`, the rows of `tables/header_requests.csv`, push.

## Stop rule for the series (the lead's proposal)
A wave that brings under 0.4 B per 1,000 units (the 186th's poor mark) ends the series: the waves after it keep only their back-ports and
their survey-2 units. Wave 9 is launched only if waves 6-8 held 0.6 or more on the Vehicle and Flyer units.

## Checked before it was written down
Run wf_a21ffc88-26a (6 Sonnet checkers told to refute the 28 items; 874k units): no function already written, no Tribes file that an
item did not name, no header clash inside a wave, every path and brief present. 26 items stood; turretw16 had two wrong names (the
status label "tick" at 0x444dd8 is pickTarget; Turret::tick is 0x444c78) and weaponw15 was taken out (below); eight fact notes applied.
The second survey's own verifiers had already turned one "fresh" unit into a back-port (GuiShapeView::onRender: the Tribes twin
FearGui::ShapeView::onRender, which the surveyor had not found).
Generator `scripts/probes/unit_wave_args.py` (gate: the 177th's hand-made flyerw7 item, PASSED); unit list
`recon/notes/wave_units_2026-12-05.json` (its `left_out` and `checked` fields say the same as this page).

## Held or left out, and why
- weaponw15 (Weapon constructor, destructor, loadShape; 1,216 B): quirk C30 (a constructor in a partial file emits the vtable and
  thunks) and the inline ESPluginInstance constructor; after run H the lead writes loadShape (744 B) alone.
- vehw18 (Vehicle constructor and destructor; 3,164 B): whole-only, needs the Vector template instances of the file end block.
- projw16 (Projectile constructors and destructor; 816 B): the C30 model first.
- Tank steering 0x4338c8, 0x434bf0, 0x432e54 and Herc float 0x49d1fc, 0x49feb0, 0x4a11ec, 0x4a1624 (7,752 B never written): the
  Vehicle turn-rate inline, at its stop rule after 99 spellings (`tables/blockers.csv`). No agents without a new idea.
- ActionCoordinator (3,232 B): no first draft; the header of run H brief hb, then a spelling round.
- Debrief buildScreen 0x542738 and the giant 0x543478 (16,560 B): the Campaign layout first (Next item 6).
- MainMenuDelegate::loadInputConfig 0x53afb4 (392 B): too small for an agent; a lead item.
- The compiler-made rows of survey 2 (static initializers, communal destructors, StaticShape constructor): whole-file only.

## Shapes looked at and not prepared
- A spelling swarm over survey 2's 112 drafts (94,029 B; 28 at 95% strict or more, 17,116 B): the 186th measured 0.36 on such rows.
  What is cheap there is lead work: 8 drafts are register-only or slot-only under -S (7,096 B: ShieldState hit and tick, ESShapeInstance
  dump, GuiSquadSummaryCtrl::onWake, GuiChatRecieve::addMessage, HudManager::show, JoinDelegate::pollMaster, the Volumetric box image):
  a `functional.csv` row each after a `try_func.py -S` re-measure.
- The 32 exact functions not in the relink (15,364 B): placement, one swaps list: the lead alone (Next item 2). The largest:
  GuiComboBox onRender 1,344 B (simGuiCombo_p9, parked), GuiChatController onWake and sendChat 1,364 B (one parked line),
  FlyLinear::step 608 B (preflight PASS on record), RecPlayerDelegate three functions 1,164 B (whole file).
- The giants and the Vehicle turn-rate inline: unchanged (Next items 3 and 6).

## Not for agents (carried over from STATUS Next item 3 of the 186th, unchanged)
- The Flyer, Turret and GuiCompList drafts are hard leftovers (0.32 B per 1,000 units on continuations): spelling rounds or headers first.
- Herc float file 2: 0x4a11ec and 0x4a1624 blocked (turn-rate). Herc file 1: 0x49e22c 72.0% (hercf_w9_p6), 0x49eb08 71.7% (hercf_w9_p4
  draft); the rest at stop or functional (PROGRESS_LOG 182nd-183rd). Vehicle explode 0x4728fc 82.4% -S (13-dword transform copy, frame;
  vehw9 report). Tank 0x42e37c 99.7% (data after code; H-053 done).
- Headers first: herc_p.h fields (W-072), vehicle_p.h requests of vehw8 (playOrderSound 93.3% -S, readPacketControlled),
  guiCompList_p.h setSelected slot 66 (0x4e9b0c; run H brief hc), vehCustController_p.h (GuiCompList +0x320, i1d0 char*).
- Near (PROGRESS_LOG 182nd): Turret 0x445fc8, 0x443cc8; vcust 0x4f10e0; Flyer 0x43b53c, 0x43c148; the AimReticle draw group.
