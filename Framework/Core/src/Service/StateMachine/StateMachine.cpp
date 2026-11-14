#include "Core/Service/StateMachine/StateMachine.hpp"

namespace pad::framework::core {

OperationMode StateMachine::getCurrentMode() const
{
   return m_currentMode;
}

TransitionResult StateMachine::requestTransition(OperationMode targetMode)
{
   if (m_currentMode == targetMode)
   {
      return TransitionResult::NO_CHANGE;
   }
   if (isValidTransition(m_currentMode, targetMode))
   {
      m_currentMode = targetMode;
      return TransitionResult::SUCCESS;
   }
   return TransitionResult::INVALID_TRANSITION;
}

bool StateMachine::isValidTransition(OperationMode current, OperationMode target) const
{
   switch (current)
   {
      case OperationMode::INIT:
         return target == OperationMode::IDLE || target == OperationMode::FAULT || target == OperationMode::SAFE_STATE;
      case OperationMode::IDLE:
         return target == OperationMode::ACTIVE || target == OperationMode::FAULT || target == OperationMode::SAFE_STATE;
      case OperationMode::ACTIVE:
         return target == OperationMode::IDLE || target == OperationMode::FAULT || target == OperationMode::SAFE_STATE;
      case OperationMode::FAULT:
         return target == OperationMode::IDLE || target == OperationMode::SAFE_STATE;
      case OperationMode::SAFE_STATE:
         return target == OperationMode::IDLE;
      default:
         return false;
   }
}

}  // namespace pad::framework::core