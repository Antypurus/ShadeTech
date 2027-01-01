#pragma once

namespace shd {

template<typename A_T, typename B_T>
struct Variant
{
private:
    union
    {
        A_T m_a;
        B_T m_b;
    };
    bool m_holds_a;

public:
    Variant() = delete;

    ~Variant()
    {
        if (this->m_holds_a) {
            this->m_a.~A_T();
        } else {
            this->m_b.~B_T();
        }
    }

    explicit Variant(A_T&& a) :
        m_a(a),
        m_holds_a(true) {};

    explicit Variant(B_T&& b) :
        m_b(b),
        m_holds_a(false)
    {
    }

    A_T& A() { return this->m_a; }
    const A_T& A() const { return this->m_a; }
    B_T& B() { return this->m_b; }
    const B_T& B() const { return this->m_b; }
    bool HoldsA() const { return this->m_holds_a; }
    bool HoldsB() const { return !this->m_holds_a; }
};

}
