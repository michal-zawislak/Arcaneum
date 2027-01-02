#pragma once

#include <QColor>
#include <QPointF>

import arcaneum.domain;

namespace arcaneum::renderer {

struct Crystal {
    QPointF middle;       // in the item, in pixels
    double height = 0.0;  // in pixels
    domain::ShardKind kind = domain::ShardKind::Shard;
    double variation = 0.0;  // from 0 up to 1, without 1
    QColor colour;
    double light = 0.0;  // from 0 (not found) to 1 (found)
};

}  // namespace arcaneum::renderer
