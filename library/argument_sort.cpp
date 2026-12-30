#pragma once

vector<int> argument_sort(const vector<pair<long long, long long>>& points,
                          long long center_x = 0, long long center_y = 0){
    [[maybe_unused]] constexpr long long limit = 1'000'000'000LL;
    assert(-limit <= center_x && center_x <= limit);
    assert(-limit <= center_y && center_y <= limit);
    assert(points.size() <= static_cast<size_t>(numeric_limits<int>::max()));

    struct direction {
        int x, y;
        int index;
    };

    auto offset = [&](int i){
        auto [x, y] = points[i];
        assert(-limit <= x && x <= limit);
        assert(-limit <= y && y <= limit);
        return direction{int(x - center_x), int(y - center_y), i};
    };
    if(points.size() == 1){
        auto d = offset(0);
        if(d.x == 0 && d.y == 0) return {};
        return {0};
    }

    vector<direction> directions;
    directions.reserve(points.size());
    for(int i = 0; i < static_cast<int>(points.size()); ++i){
        auto d = offset(i);
        if(d.x != 0 || d.y != 0) directions.push_back(d);
    }

    // 各半平面内では外積の符号だけで偏角の大小が決まる。
    auto middle = partition(directions.begin(), directions.end(), [](const direction& d){
        return d.y > 0 || (d.y == 0 && d.x > 0);
    });
    auto compare = [](const direction& a, const direction& b){
        long long cross = 1LL * a.x * b.y - 1LL * a.y * b.x;
        if(cross != 0) return cross > 0;
        return a.index < b.index;
    };
    sort(directions.begin(), middle, compare);
    sort(middle, directions.end(), compare);

    vector<int> result;
    result.reserve(directions.size());
    for(const auto& d : directions) result.push_back(d.index);
    return result;
}
