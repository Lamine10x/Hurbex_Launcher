#pragma once
// Une seule instance de Hurbex (F-NO-05). La deuxième prévient la première puis se ferme.

namespace hurbex {

class SingleInstance {
public:
    SingleInstance();
    ~SingleInstance();
    SingleInstance(const SingleInstance&) = delete;
    SingleInstance& operator=(const SingleInstance&) = delete;

    [[nodiscard]] bool isFirst() const { return first_; }

private:
    void* mutex_ = nullptr; // HANDLE
    bool first_ = false;
};

} // namespace hurbex
