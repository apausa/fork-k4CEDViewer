# Adds breakpoints to any steering file, for example:
# k4run k4_event_display_CLD.py breakpoint.py --ced-stop-after draw_simths draw_vtx
# k4run reco.py breakpoint.py --ced-step-through-every

from Configurables import ApplicationMgr, AuditorSvc, CEDAuditor
from k4FWCore.parseArgs import parser

parser.add_argument("--ced-stop-after", nargs="+", default=[], metavar="ALG", help="Stop after these algorithms")
parser.add_argument("--ced-step-through-every", action="store_true", help="Stop after every algorithm")
args = parser.parse_known_args()[0]

auditor = CEDAuditor("CEDAuditor", StopAfterSome=args.ced_stop_after, StepThroughEvery=args.ced_step_through_every)
AuditorSvc().Auditors += [auditor]
ApplicationMgr().AuditAlgorithms = True
