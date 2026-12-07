#
# Copyright (c) 2020-2026 Key4hep-Project.
#
# This file is part of Key4hep.
# See https://key4hep.github.io/key4hep-doc/ for further info.
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#     http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.
#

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
