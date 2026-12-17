/*
 * Copyright (c) 2020-2026 Key4hep-Project.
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

#include "EventStoreDrawer.h"
#include "k4GaudiCED.h"
#include "k4GaudiCEDUtils.h"

#include "podio/CollectionBase.h"

#include <exception>
#include <string>
#include <vector>

// Call it from a breakpoint inside an algorithm, to visualize a collection that is still a local variable
extern "C" void visualize_breakpoint_in_k4ced(const char* name, const podio::CollectionBase* collection) {
  auto& log = k4ced::GlobalLog::instance();

  const unsigned oldLevel = log.level();
  const std::string oldName = log.name();
  const std::vector<std::string> oldDescriptions = k4ced::k4GaudiCED::layerDescriptions();

  // Change the log settings
  log.level() = k4ced::LogLevel::Info;
  log.name() = "visualize_breakpoint_in_k4ced";

  try {
    const std::string collectionName = name ? name : "";

    k4ced::k4GaudiCED::connect();
    k4ced::resetEventStore();
    k4ced::drawEventStore();

    // Draw breakpoint data on top of the detector and the event store
    if (collection && !k4ced::drawCollection(collectionName, *collection)) {
      k4ced::warning() << "Cannot draw " << collectionName << ": type " << collection->getTypeName()
                       << " is not supported" << std::endl;
    }

    k4ced::k4GaudiCED::sendEvent();
    k4ced::k4GaudiCED::clearEvent();
    k4ced::resetEventStore();
  } catch (const std::exception& e) {
    k4ced::error() << "visualize_breakpoint_in_k4ced failed: " << e.what() << std::endl;
  } catch (...) {
    k4ced::error() << "visualize_breakpoint_in_k4ced failed" << std::endl;
  }

  // Reset the log settings and the layer descriptions
  log.level() = oldLevel;
  log.name() = oldName;
  k4ced::k4GaudiCED::layerDescriptions() = oldDescriptions;
}
