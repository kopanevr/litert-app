#pragma once

//

#include <optional>
#include <memory>
#include <vector>

//

#include "i_predictor.hpp"

//

namespace inference::application {
class DetectionService {
public:
  /// @brief
  /// @param detector
  /// @return
  [[nodiscard]] static std::optional<DetectionService> create(std::shared_ptr<IDetector> detector) noexcept {
    if (!detector) {
      return std::nullopt;
    }
    return DetectionService(std::move(detector));
  }

  /// @brief
  /// @param frame
  /// @return
  std::vector<Detection> process(const ImageView &frame) {
    auto result = processImpl(frame);
    return result;
  }
private:
  explicit DetectionService(std::shared_ptr<IDetector> detector)
      : detector_(std::move(detector)) {}

  /// @brief
  /// @param frame
  /// @return
  std::vector<Detection> processImpl(const ImageView &frame) {
    auto detections = detector_->predict(frame);
    return detections;
  }

private:
  std::shared_ptr<IDetector> detector_;
};
} // inference::application
