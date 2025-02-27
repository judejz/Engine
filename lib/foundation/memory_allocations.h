#include <string>

class FlutterMemoryAllocations {
public:
    static FlutterMemoryAllocations& instance() {
        static FlutterMemoryAllocations instance;
        return instance;
    }
 
    void dispatchObjectCreated(const std::string& library, const std::string& className, void* object) {
    }
 
    void dispatchObjectDisposed(void* object) {
    }
};

