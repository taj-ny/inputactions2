#include <inputactions/input/InputEvent.h>

namespace InputActions
{

InputEvent::InputEvent(std::shared_ptr<InputDevice> sender)
    : m_sender(std::move(sender))
{
}

KeyboardKeyEvent::KeyboardKeyEvent(std::shared_ptr<InputDevice> sender)
    : InputEvent(std::move(sender))
{
}

PointerButtonEvent::PointerButtonEvent(std::shared_ptr<InputDevice> sender)
    : InputEvent(std::move(sender))
{
}

PointerMotionEvent::PointerMotionEvent(std::shared_ptr<InputDevice> sender)
    : InputEvent(std::move(sender))
{
}

PointerFrameEvent::PointerFrameEvent(std::shared_ptr<InputDevice> sender)
    : InputEvent(std::move(sender))
{
}

}