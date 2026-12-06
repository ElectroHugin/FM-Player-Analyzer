#include "RatingCurve.h"

#include <algorithm>
#include <cmath>

namespace fm {

RatingCurve RatingCurve::linear(double weight)
{
    RatingCurve result;
    result.weight = weight;
    for (int i = 0; i < 20; ++i)
        result.shape[i] = i / 19.0;
    return result;
}

bool RatingCurve::isValid() const
{
    if (!std::isfinite(baseline) || !std::isfinite(baseline + weight)
        || !std::isfinite(weight) || weight < 0.0 || shape.front() != 0.0
        || shape.back() != 1.0)
        return false;
    double previous = 0.0;
    for (double point : shape) {
        if (!std::isfinite(point) || point < previous || point > 1.0)
            return false;
        previous = point;
    }
    return true;
}

std::optional<double> RatingCurve::contribution(int value) const
{
    if (!isValid() || value < 1 || value > 20)
        return std::nullopt;
    return baseline + weight * shape[value - 1];
}

std::optional<double> RatingCurve::expectedContribution(int low, int high) const
{
    if (!isValid() || low < 1 || high > 20 || low > high)
        return std::nullopt;
    // Sum normalized shape first: finite weights near DBL_MAX must not cause
    // overflow solely because a range contains several observations.
    double mean = 0.0;
    for (int value = low; value <= high; ++value)
        mean += shape[value - 1] / (high - low + 1);
    return baseline + weight * std::clamp(mean, 0.0, 1.0);
}

CurveScore evaluateCurves(const std::vector<CurveObservation> &observations)
{
    CurveScore score;
    double denominator = 0.0;
    double numerator = 0.0;
    for (const auto &observation : observations) {
        if (!observation.curve.isValid() || !std::isfinite(observation.roleFactor)
            || observation.roleFactor < 0.0) {
            score.status = CurveScore::Status::InvalidInput;
            return score;
        }
        const double weight = observation.curve.weight * observation.roleFactor;
        if (!std::isfinite(weight)) {
            score.status = CurveScore::Status::InvalidInput;
            return score;
        }
        if (weight == 0.0)
            continue;
        if (observation.low == 0 && observation.high == 0) {
            score.status = CurveScore::Status::MissingAttribute;
            return score;
        }
        const auto contribution = observation.curve.expectedContribution(observation.low,
                                                                         observation.high);
        if (!contribution) {
            score.status = CurveScore::Status::InvalidInput;
            return score;
        }
        score.absolute += *contribution * observation.roleFactor;
        auto relative = observation.curve;
        relative.baseline = 0;
        numerator += *relative.expectedContribution(observation.low, observation.high) * observation.roleFactor;
        denominator += weight;
        if (!std::isfinite(score.absolute) || !std::isfinite(denominator)) {
            score.absolute = 0.0;
            score.status = CurveScore::Status::InvalidInput;
            return score;
        }
    }
    if (denominator == 0.0)
        return score;
    score.status = CurveScore::Status::Available;
    score.normalized = std::clamp(numerator / denominator * 100.0, 0.0, 100.0);
    return score;
}

std::optional<std::vector<double>> isotonicFit(const std::vector<double> &values)
{
    if (values.empty())
        return std::nullopt;
    struct Block { long double mean; size_t count; };
    std::vector<Block> blocks;
    for (double value : values) {
        if (!std::isfinite(value))
            return std::nullopt;
        blocks.push_back({value, 1});
        while (blocks.size() > 1 && blocks[blocks.size() - 2].mean > blocks.back().mean) {
            const auto right = blocks.back();
            blocks.pop_back();
            auto &left = blocks.back();
            const auto count = left.count + right.count;
            left.mean = left.mean * (static_cast<long double>(left.count) / count)
                        + right.mean * (static_cast<long double>(right.count) / count);
            left.count = count;
        }
    }
    std::vector<double> result;
    result.reserve(values.size());
    for (const auto &block : blocks)
        result.insert(result.end(), block.count, static_cast<double>(block.mean));
    return result;
}

std::optional<RatingCurve> isotonicCurve(const std::vector<int> &levels,
                                         const std::vector<double> &points, double cutoff)
{
    if (!std::isfinite(cutoff) || cutoff < 0.0 || levels.size() < 2
        || levels.size() != points.size() || levels.front() != 1 || levels.back() > 20)
        return std::nullopt;
    for (size_t i = 1; i < levels.size(); ++i)
        if (levels[i] <= levels[i - 1])
            return std::nullopt;
    const auto fit = isotonicFit(points);
    if (!fit)
        return std::nullopt;
    const double total = fit->back() - fit->front();
    if (!std::isfinite(total))
        return std::nullopt;
    if (total <= cutoff)
        return RatingCurve::linear(0.0);
    RatingCurve result;
    result.weight = total;
    for (int x = 1; x <= 20; ++x) {
        if (x >= levels.back()) {
            result.shape[x - 1] = 1.0;
            continue;
        }
        size_t segment = 0;
        while (x > levels[segment + 1])
            ++segment;
        const double fraction = double(x - levels[segment]) / (levels[segment + 1] - levels[segment]);
        result.shape[x - 1] = ((*fit)[segment] - fit->front()
                              + ((*fit)[segment + 1] - (*fit)[segment]) * fraction) / total;
    }
    return result.isValid() ? std::optional<RatingCurve>(result) : std::nullopt;
}

} // namespace fm
