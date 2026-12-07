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

#pragma once

#include "podio/CollectionBase.h"

#include <string>
#include <utility>
#include <vector>

namespace k4ced {

// Returns every collection in the Gaudi event store.
std::vector<std::pair<std::string, const podio::CollectionBase*>> getEventStoreCollections();

// Draws one collection with the default parameters of its type
bool drawCollection(const std::string& name, const podio::CollectionBase& coll);

// Draws every collection from the Gaudi event store
void drawEventStore();

// Resets the log of drawn collections so the next event is drawn
void resetEventStore();

} // namespace k4ced
