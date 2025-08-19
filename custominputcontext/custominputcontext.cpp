#include <custominputcontext.h>

CustomInputContext::CustomInputContext() :
    m_focusObject(nullptr)
{
    qDebug() << "CustomInputContext created";
}

CustomInputContext::~CustomInputContext()
{
}

bool CustomInputContext::isValid() const
{
    return true;
}

bool CustomInputContext::isInputPanelVisible() const
{
    return true;
}

void CustomInputContext::setFocusObject(QObject *object)
{
    m_focusObject = object;
    qDebug() << "=== CustomInputContext::setFocusObject() called with:" << object;
}


