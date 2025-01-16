#ifndef FLUTTER_FLOW_PLACEHOLDER_SPAN_H_
#define FLUTTER_FLOW_PLACEHOLDER_SPAN_H_

#include "inline_span.h"
#include "text_style.h"
#include "text_span.h"
#include "text_painter.h"
#include "alignment.h"
#include <string>

namespace flutter {

class PlaceholderSpan : public InlineSpan {
public:
  enum class Alignment {
    Bottom,
    Baseline,
    AboveBaseline,
    BelowBaseline
  };

  PlaceholderSpan(Alignment alignment = Alignment::Bottom, const TextBaseline* baseline = nullptr, const TextStyle* style = nullptr);

  static const int placeholderCodeUnit = 0xFFFC;

  void computeToPlainText(std::stringstream& buffer, bool includeSemanticsLabels = true, bool includePlaceholders = true) override;

  void computeSemanticsInformation(std::vector<InlineSpanSemanticsInformation>& collector) override;

  // void debugFillProperties(DiagnosticPropertiesBuilder* properties) override;

  // bool debugAssertIsValid() override;

private:
  Alignment alignment_;
  const TextBaseline* baseline_;
  const TextStyle* style_;
};

}  // namespace flutter

#endif  // FLUTTER_FLOW_PLACEHOLDER_SPAN_H_