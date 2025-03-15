template <class EventType>
void EventManager::EventState<EventType>::set(const bool state, const EventType& event)
{
    m_state = state;
    if (m_state)
        m_event = event;
}

template <class EventType>
bool EventManager::EventState<EventType>::get(Event& event) const
{
    if (m_state)
    {
        event.reset<EventType>();
        event.get<EventType>() = m_event;
    }
    return m_state;
}
