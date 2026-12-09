# k4CEDViewer

Port of the CEDViewer package from iLCSoft to use Gaudi and EDM4hep (replacing Marlin and LCIO).

### this is WIP ...

## Dependencies

- CED

- PODIO/EDM4hep

- Gaudi

- k4FWCore

## Compilation

Run, from the `k4CEDViewer` directory:

```bash
source /cvmfs/sw.hsf.org/key4hep/setup.sh
k4_local_repo
mkdir build
cd build
cmake .. -DCMAKE_INSTALL_PREFIX=../install -G Ninja
ninja install
```

On arm architectures, e.g. MacOS you can supress warning wrt a subtle abi change in std:pair in DD4hep with

```
cmake .. -DCMAKE_INSTALL_PREFIX=../install -DCMAKE_CXX_FLAGS="-Wno-psabi" -G Ninja
```

Alternatively you can source the nightlies instead of the releases:

```bash
source /cvmfs/sw-nightlies.hsf.org/key4hep/setup.sh
```

Note that if you source the releases and use the current version of this repository this is not guaranteed to work as there could be changes since this repository was built for the release. What you can do in this case is to checkout a previous tag, for example:

```bash
git checkout v0.5.0
```

This is because the releases are only built with tagged versions of the packages. With the nightlies this repository should always work; if it doesn't please [open an issue](https://github.com/key4hep/k4CEDViewer/issues/new/choose).

## Execute Examples

Make sure that `k4CEDViewer/install/lib` and `k4CEDViewer/install/python` are in `LD_LIBRARY_PATH` and `PYTHONPATH` respectively (`k4_local_repo` should take care of this). If they are not, they can be added by running:

```bash
export LD_LIBRARY_PATH=$PWD/install/lib:$LD_LIBRARY_PATH
export PYTHONPATH=$PWD/install/python:$PYTHONPATH
```

and then run the examples like this:

```bash
glced &
k4run ./k4CEDViewer/options/k4_event_display.py --Input=../ILDConfig/StandardConfig/production/E250-SetA.P4f_ww_h.Gwhizard-2_8_5.eL.pR.I500066.1_REC.edm4hep.root --compactFile=$k4geo_DIR/FCCee/ILD_FCCee/compact/ILD_FCCee_v01/ILD_FCCee_v01.xml --log-level=info
```

In `glced`, double-click an object to print it. In the terminal, press Enter to continue, or type `q` and Enter to finish the current event and end the job.

## Breakpoints after an algorithm

To stop a job after some algorithms and look at the event so far, add `breakpoint.py` after the steering file.

```bash
glced &
k4run <steering>.py ./k4CEDViewer/options/breakpoint.py --stop-after-some <algorithm> <algorithm>
k4run <steering>.py ./k4CEDViewer/options/breakpoint.py --stop-after-every
```

- `--stop-after-some` stops after the named algorithms.
- `--stop-after-every` stops after every algorithm (except the Reader, Writer and sequencers).

At each predefined stop, `glced` shows the detector and every collection in the event store at that point.

In other jobs such as reconstruction, the first stop already shows all the input, because it is read before the first algorithm.

<img width="1740" height="1426" alt="image" src="https://github.com/user-attachments/assets/03b5e520-4c2e-427b-b9b6-2d34d391a768" />

Each later stop adds what the algorithms since the previous stop produced.

<table>
    <tr>
        <td align="center" width="50%"> <img width="100%" alt="After VXDEndcapDigitiser" src="https://github.com/user-attachments/assets/fedb488f-9f3d-49ca-9f59-8eb90480b759" /> <br> <em>2. After VXDEndcapDigitiser</em> </td>
        <td align="center" width="50%"> <img width="100%" alt="After InnerPlanarDigiProcessor" src="https://github.com/user-attachments/assets/583676ac-fed3-473f-86a8-1b7422d89393" /> <br> <em>3. After InnerPlanarDigiProcessor</em> </td>
    </tr>
    <tr>
        <td align="center" width="50%"> <img width="100%" alt="After InnerEndcapPlanarDigiProcessor" src="https://github.com/user-attachments/assets/9b721a04-c5e2-4f1b-9df1-f4f3a02de179" /> <br> <em>4. After InnerEndcapPlanarDigiProcessor</em> </td>
        <td align="center" width="50%"> <img width="100%" alt="After OuterPlanarDigiProcessor" src="https://github.com/user-attachments/assets/b4cc91be-0a4c-4bfb-af32-84a3af091d1a" /> <br> <em>5. After OuterPlanarDigiProcessor</em> </td>
    </tr>
</table>

And in an event display job, a stop shows what the display has drawn so far.

Breakpoints only work in single-threaded jobs. In reconstruction chains made of wrapped Marlin processors, the results are converted to EDM4hep only at the end. For CLD, you can run `CLDReconstruction.py` with `--native` to visualize the tracking output in each step.

## Breakpoints inside an algorithm

Algorithms keep their output in local variables until they return, so the breakpoints above only show it once the algorithm has finished. To see it while the algorithm is still building it, stop the job at a line inside the algorithm with GDB and call `visualize_breakpoint_in_k4ced`. The server then shows the detector, every collection in the event store so far, and the chosen collection on top.

### 1. Build package with algorithms

First build the package with the algorithm in Debug mode, so that GDB can stop at any line and read local variables. For example, for [k4Reco](https://github.com/key4hep/k4Reco). It currently needs the nightlies so build k4CEDViewer with the nightlies too.

```bash
source /cvmfs/sw-nightlies.hsf.org/key4hep/setup.sh
git clone https://github.com/key4hep/k4Reco.git
cd k4Reco
mkdir build
cd build
cmake .. -DCMAKE_BUILD_TYPE=Debug -DBUILD_TESTING=OFF -DCMAKE_INSTALL_PREFIX=../install -G Ninja
ninja install
cd ..
k4_local_repo
```

### 2. Run job under GDB

Then run the job under GDB. For CLD, k4Reco algorithms only run with `--native`.

```bash
glced &
gdb -ex "set breakpoint pending on" -ex "handle SIGPIPE nostop noprint pass" --args python $(which k4run) <reconstruction>/CLDReconstruction.py <k4CEDViewer>/k4CEDViewer/options/breakpoint.py --native --inputFiles <SIM file> --outputBasename <name> --num-events 1
```

#### 3. Set breakpoint

And set a breakpoint at the GDB prompt, for example on the line in `ConformalTracking.cpp` that adds each fitted track to `outputTrackCollection`. The job stops before each track is added, so each call only shows the tracks found so far. `continue` goes on to the next stop, and `delete` followed by continue runs the job to the end.

```
(gdb) break ConformalTracking.cpp:761
(gdb) run
(gdb) call visualize_breakpoint_in_k4ced("outputTrackCollection", (podio::CollectionBase*)&outputTrackCollection)
(gdb) continue
```

In `visualize_breakpoint_in_k4ced()`, the first argument is the corresponding layer name, and the second one is the actual collection (`podio::CollectionBase*` cast). Only pass PODIO collections, anything else can crash the job. Also collections of a type that k4CEDViewer can't draw are skipped with a warning.

As with the breakpoints after an algorithm, this only works in single-threaded jobs. In jobs with `Draw*` algorithms, such as the event display, the call also clears what those algorithms have drawn so far in the event.

### Continuous integration (CI) in forks

If this repository is forked instead of used as a template, CI will not work by default, because GitHub disables workflows by default in forks of foreign repositories. Workflows can be enabled by going to the Actions tab and clicking the green button labeled `I understand my workflows, go ahead and enable them`.

If this is not done, no workflows will run, for example, after making a pull request. In addition, scheduled workflows are also disabled by default and require an additional step to be enabled manually from the Actions tab. The workflows that are disabled will have `disabled` next to them (at the time of writing, the only one is the `Key4hep build`).

## References:

These could perhaps be usefule for newcomers.

1. [lhcb-98-064 COMP](https://cds.cern.ch/record/691746/files/lhcb-98-064.pdf)
2. [Hello World in the Gaudi Framework](https://lhcb.github.io/DevelopKit/02a-gaudi-helloworld)
