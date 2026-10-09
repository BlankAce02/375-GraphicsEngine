/// \file KeyBuffer.cpp
/// \brief Implementation of the KeyBuffer class.
/// \author Calvin Becker
/// \version A04

#include "KeyBuffer.hpp"

namespace
{
  /// \brief Checks whether a key can be used as an index into the buffer.
  /// \param[in] key A GLFW_KEY_? constant.
  /// \return True if key is in range, false otherwise (e.g. GLFW_KEY_UNKNOWN).
  bool
  isValidKey (int key)
  {
    return key >= 0 && key <= GLFW_KEY_LAST;
  }
}

KeyBuffer::KeyBuffer ()
{
  reset ();
}

void
KeyBuffer::setKeyDown (int key)
{
  if (isValidKey (key))
  {
    keyIsPressed[key] = true;
  }
}

void
KeyBuffer::reset ()
{
  for (bool& pressed : keyIsPressed)
  {
    pressed = false;
  }
}

void
KeyBuffer::setKeyUp (int key)
{
  if (isValidKey (key))
  {
    keyIsPressed[key] = false;
  }
}

bool
KeyBuffer::isKeyDown (int key) const
{
  return isValidKey (key) && keyIsPressed[key];
}
