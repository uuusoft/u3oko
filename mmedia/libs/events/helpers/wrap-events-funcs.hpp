#pragma once
/**
\file       wrap-events-funcs.hpp
\date       01.08.2017
\author     Erashov Anton erashov2026@proton.me
*/

namespace libs::events::helpers
{
/// Вспомогательная функция для добавления сообщению признака синхронности
/// \param[in]  msg  базовое сообщение
/// \return     сообщение
inline auto
wrap_sync_msg (IEvent::ptr msg) -> IEvent::ptr
{
  ::libs::utility::checks::throw_if (nullptr != ::libs::iproperties::helpers::cast_event< IAnswerEvent > (msg), "try sync answer event");
  ::libs::utility::checks::throw_if (nullptr != ::libs::iproperties::helpers::cast_event< ISyncEvent > (msg), "try sync sync event");
  auto [evnt, revnt] { libs::iproperties::helpers::create_event< ISyncEvent > () };
  revnt->set_msg (msg);
  return evnt;
}

/// Вспомогательная функция для добавлению сообщению признака запроса
/// \param[in]  msg  базовое сообщение
/// \return     сообщение
inline auto
wrap_request_msg (IEvent::ptr msg) -> IEvent::ptr
{
  ::libs::utility::checks::throw_if (nullptr != ::libs::iproperties::helpers::cast_event< ISyncEvent > (msg), "try request sync event");
  ::libs::utility::checks::throw_if (nullptr != ::libs::iproperties::helpers::cast_event< IAnswerEvent > (msg), "try request answer event");
  ::libs::utility::checks::throw_if (nullptr != ::libs::iproperties::helpers::cast_event< IRequestEvent > (msg), "try request request event");
  auto [evnt, revnt] { ::libs::iproperties::helpers::create_event< IRequestEvent > () };
  revnt->set_msg (msg);
  return evnt;
}

/// Вспомогательная функция для добавлению сообщению признака запроса
/// \param[in]  msg  базовое сообщение
/// \return     сообщение
inline auto
wrap_answer_msg (IEvent::ptr msg) -> IEvent::ptr
{
  ::libs::utility::checks::throw_if (nullptr != ::libs::iproperties::helpers::cast_event< ISyncEvent > (msg), "try answer sync event");
  ::libs::utility::checks::throw_if (nullptr != ::libs::iproperties::helpers::cast_event< IAnswerEvent > (msg), "try answer answer event");
  ::libs::utility::checks::throw_if (nullptr != ::libs::iproperties::helpers::cast_event< IRequestEvent > (msg), "try answer request event");
  auto [evnt, revnt] { ::libs::iproperties::helpers::create_event< IAnswerEvent > () };
  revnt->set_msg (msg);
  return evnt;
}

/// Вспомогательная функция для добавлению сообщению идентификатора последовательности
/// \param[in]  msg  базовое сообщение
/// \param[in]  id   опциональный идентификатор последовательности. Если передана пустой идентификатор, он геренируется случайным образом
/// \return     сообщение
inline auto
wrap_seq_msg (
  IEvent::ptr        msg,
  ISeqEvent::id_type id = ISeqEvent::id_type ()) -> IEvent::ptr
{
  ::libs::utility::checks::throw_if (nullptr != ::libs::iproperties::helpers::cast_event< ISeqEvent > (msg), "try seq seq event");
  auto [evnt, revnt] { ::libs::iproperties::helpers::create_event< ISeqEvent > () };
  revnt->set_msg (msg);
  revnt->set_seq_id (id.empty () ? ISeqEvent::id_type (boost::uuids::random_generator () ()) : id);
  return evnt;
}
}   // namespace libs::events::helpers
