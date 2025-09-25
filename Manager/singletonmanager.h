#ifndef SINGLETONMANAGER_H
#define SINGLETONMANAGER_H

template<typename T>
class SingletonManager
{
public:
    static T& instance() {
        static T instance;
        return instance;
    }

protected:
    SingletonManager() = default;
    ~SingletonManager() = default;

    // 복사/대입 금지
    SingletonManager(const SingletonManager&) = delete;
    SingletonManager& operator=(const SingletonManager&) = delete;
};

#endif // SINGLETONMANAGER_H
