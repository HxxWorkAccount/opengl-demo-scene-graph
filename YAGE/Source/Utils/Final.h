#pragma once

namespace YAGE::Utils {

template<typename Callable>
class FinalAction
{
    Callable m_finalCall;

public:
    FinalAction(Callable finalCall): m_finalCall{finalCall} { }
    ~FinalAction() {
        m_finalCall();
    }
};

template<typename F>
FinalAction<F> finally(F releaseFunc) {
    return FinalAction<F>(releaseFunc);
}

}  // namespace YAGE::Utils
