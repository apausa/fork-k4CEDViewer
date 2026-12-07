/*
 * Copyright (c) 2020-2024 Key4hep-Project.
 *
 * This file is part of Key4hep.
 * See https://key4hep.github.io/key4hep-doc/ for further info.
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#pragma once

#include "edm4hep/CalorimeterHitCollection.h"
#include "edm4hep/ClusterCollection.h"
#include "edm4hep/MCParticleCollection.h"
#include "edm4hep/ReconstructedParticleCollection.h"
#include "edm4hep/SimCalorimeterHitCollection.h"
#include "edm4hep/SimTrackerHitCollection.h"
#include "edm4hep/TrackCollection.h"
#include "edm4hep/TrackerHit3DCollection.h"
#include "edm4hep/TrackerHitPlaneCollection.h"
#include "edm4hep/VertexCollection.h"

#include <string>

namespace k4ced {

// Parameters for drawing SimTrackerHits.
struct SimTrackerHitsParams {
  int layer = 1;
  int size = 2;
  int marker = 0;
  unsigned colorScheme = 12;
};

// Parameters for drawing SimCalorimeterHits.
struct SimCalorimeterHitsParams {
  int layer = 2;
  int size = 2;
  int marker = 0;
  unsigned colorScheme = 12;
};

// Parameters for drawing Vertices.
struct VerticesParams {
  int layer = 6;
  int size = 2;
  int marker = 3;
  unsigned colorScheme = 12;
};

// Parameters for drawing CalorimeterHits.
struct CalorimeterHitsParams {
  int layer = 12;
  int size = 2;
  int marker = 0;
  int color = 0xee0000; // #F00 (red)
};

// Parameters for drawing TrackerHits.
struct TrackerHitsParams {
  int layer = 11;
  int size = 2;
  int marker = 0;
  int color = 0xee0000; // #F00 (red)
};

// Parameters for drawing Jets.
struct JetsParams {
  int layer = 4;
};

// Parameters for drawing MCParticles.
struct MCParticlesParams {
  int layer = 0;
  int size = 3;
  double mcpECut = 0.01; // GeV
  bool usingParticleGun = false;
  bool drawMCParticlesCreatedInSimulation = false;
};

// Parameters for drawing Tracks.
struct TracksParams {
  int layer = 5;
  int size = 3;
  int marker = 0;
  int drawHelixForTracks = 1; // -1: none, 0: default, 1: atIP, 2: atFirstHit, 3: atLastHit, 4: atCalorimeter
  float lineThickness = 1.;
  bool useColorForHelixTracks = false; // 0: disabled (lightgrey), 1: enabled
  unsigned colorScheme = 0;
};

// Parameters for drawing Clusters.
struct ClustersParams {
  int layer = 8;
  int size = 2;
  int marker = 0;
  unsigned colorScheme = 10;
  bool drawEllipsoidForPFOClusters = false;
  bool colorEnergy = false;
  bool colorEnergyAuto = false;
  double colorEnergyMin = 0.;
  double colorEnergyMax = 10.;
  double colorEnergySaturation = 0.8;
  double colorEnergyValue = 0.8;
};

// Parameters for drawing ReconstructedParticles.
struct ReconstructedParticlesParams {
  int layer = 9;
  int size = 2;
  int marker = 0;
  bool drawHelixForPFOs = true;
  float lineThickness = 1.;
  bool useColorForHelixTracks = false;
  unsigned colorScheme = 10;
  bool drawEllipsoidForPFOClusters = false;
  bool colorByEnergy = false;
  bool colorByEnergyAuto = false;
  double colorByEnergyMin = 0.;
  double colorByEnergyMax = 10.;
  double colorByEnergySaturation = 0.8;
  double colorByEnergyValue = 0.8;
};

// Draws one SimTrackerHit collection.
void drawSimTrackerHits(const edm4hep::SimTrackerHitCollection& col, const SimTrackerHitsParams& p);

// Draws one SimCalorimeterHit collection.
void drawSimCalorimeterHits(const edm4hep::SimCalorimeterHitCollection& col, const SimCalorimeterHitsParams& p);

// Draws one Vertex collection.
void drawVertices(const edm4hep::VertexCollection& col, const VerticesParams& p, unsigned colorCode);

// Draws one CalorimeterHit collection.
void drawCalorimeterHits(const edm4hep::CalorimeterHitCollection& col, const CalorimeterHitsParams& p);

// Draws one TrackerHit3D or TrackerHitPlane collection.
template <class Collection>
void drawTrackerHits(const Collection& col, const TrackerHitsParams& p);

// Draws one Jet collection, with each jet as a cone.
void drawJets(const edm4hep::ReconstructedParticleCollection& col, const JetsParams& p);

// Draws one MCParticle collection. layerDescription is added to the layer if any particle is drawn.
void drawMCParticles(const edm4hep::MCParticleCollection& col, const std::string& layerDescription,
                     const MCParticlesParams& p);

// Draws one Track collection. layerDescription is added to the layer if any track is drawn.
void drawTracks(const edm4hep::TrackCollection& col, const std::string& layerDescription, const TracksParams& p);

// Draws one Cluster collection, optionally with an ellipsoid per cluster.
void drawClusters(const edm4hep::ClusterCollection& col, const ClustersParams& p);

// Draws one ReconstructedParticle collection: the hits of its clusters and tracks, and a helix for charged ones.
void drawReconstructedParticles(const edm4hep::ReconstructedParticleCollection& col,
                                const ReconstructedParticlesParams& p);

} // namespace k4ced
