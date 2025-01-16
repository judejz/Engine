namespace keels {

// Pointer event data structure
struct flutter::PointerData {
  int64_t timestamp;
  PointerChange change;
  int32_t pointer;
  double physical_x;
  double physical_y;
  // ... other properties
};

// Pointer router
class PointerRouter {
public:
  using PointerRoute = std::function<void(const flutter::PointerData&)>;

  void addRoute(int pointer, PointerRoute route);
  void removeRoute(int pointer);
  void route(const flutter::PointerData& event);

private:
  std::unordered_map<int, std::vector<PointerRoute>> routes_;
};

} // namespace keels