#pragma once

#include <cstdint>

#include "Core/Model/OperationMode.hpp"

namespace pad::framework::core {

enum class TransitionResult
{
   SUCCESS,
   NO_CHANGE,
   INVALID_TRANSITION
};

class StateMachine
{
public:
   StateMachine() = default;
   StateMachine(const StateMachine&) = delete;
   StateMachine& operator=(const StateMachine&) = delete;

   OperationMode getCurrentMode() const;
   TransitionResult requestTransition(OperationMode targetMode);

private:
   bool isValidTransition(OperationMode current, OperationMode target) const;

   OperationMode m_currentMode = OperationMode::INIT;
};

}  // namespace pad::framework::core