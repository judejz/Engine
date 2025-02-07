#ifndef AUTOFILL_H
#define AUTOFILL_H
#include <string>

namespace keels {
class AutofillConfiguration {
public:
    static AutofillConfiguration create(const std::string& uniqueIdentifier);

    AutofillConfiguration(const AutofillConfiguration&) = delete;
    AutofillConfiguration& operator=(const AutofillConfiguration&) = delete;

    bool isEnabled() const;
    const std::string& getUniqueIdentifier() const;

private:
    AutofillConfiguration(bool enabled, const std::string& uniqueIdentifier);

    const bool enabled_;
    const std::string uniqueIdentifier_;
};
}
#endif // AUTOFILL_H