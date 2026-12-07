# Adds breakpoints to any steering file, for example:
# k4run k4_event_display_CLD.py breakpoint.py --stop-after-some draw_simths draw_vtx
# k4run reco.py breakpoint.py --stop-after-every

from Configurables import ApplicationMgr, AuditorSvc, CEDAuditor
from k4FWCore.parseArgs import parser

parser.add_argument("--stop-after-some", nargs="+", default=[], metavar="ALG", help="Stop after these algorithms")
parser.add_argument("--stop-after-every", action="store_true", help="Stop after every algorithm")
args = parser.parse_known_args()[0]

auditor = CEDAuditor("CEDAuditor", StopAfterSome=args.stop_after_some, StopAfterEvery=args.stop_after_every)
AuditorSvc().Auditors += [auditor]
ApplicationMgr().AuditAlgorithms = True
