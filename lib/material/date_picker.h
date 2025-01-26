#ifndef DATE_PICKER_H
#define DATE_PICKER_H

// TODO remove widget
class StatelessWidget {};

class DayHeaders : public StatelessWidget {
public:
    DayHeaders() = default;
};

// TODO flutter/lib/rendering/sliver_grid.h to cpp
class SliverGridDelegate {};

class MonthItemGridDelegate : public SliverGridDelegate {
    MonthItemGridDelegate() = default;
};

#endif // DATE_PICKER_H