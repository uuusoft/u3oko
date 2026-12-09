/**
\file       beast-websocket-session.cpp
\author     Erashov Anton erashov2026@proton.me
\date       31.03.2026
\original   https://github.com/boostorg/beast/blob/develop/example/http/server/async/http_server_async.cpp
*/
// #define U3_DBG_LOG_LEVEL_ENABLE
#include "../../-http-module-includes-int.hpp"
#include "mmedia/dnodes/terminals/video_sender/-video-sender-const-vals.hpp"
#include "../../-http-module-syn.hpp"

namespace modules::mhttp::impl::beast
{
websocket_session::websocket_session (
  boost::asio::ip::tcp::socket&& socket,
  shared_state_ptr_type          shared_state) :

  ws_ (std::move (socket)),
  shared_state_ (std::move (shared_state))
{
  U3_CALL_TRACE;
}


websocket_session::~websocket_session ()
{
  U3_CALL_TRACE;
  //  Remove this session from the list of active sessions
  shared_state_->leave (this);
}


void
websocket_session::on_accept (boost::beast::error_code ec)
{
  U3_CALL_TRACE;
  if (ec)
  {
    return u3beast_fail (ec, "websocket_session::accept");
  }

  shared_state_->join (this);
  // Read a message
  do_read ();
}


auto
websocket_session::do_read () -> void
{
  // Read a message into our buf
  ws_.async_read (
    buf_,
    boost::beast::bind_front_handler (
      &websocket_session::on_read,
      shared_from_this ()));
}


auto
websocket_session::on_read (
  boost::beast::error_code ec,
  std::size_t              bytes_transferred) -> void
{
  U3_CALL_TRACE_DBG;
  boost::ignore_unused (bytes_transferred);
  if (ec == appl::syn::websocket::error::closed)
  {
    return;
  }
  if (ec)
  {
    return u3beast_fail (ec, "websocket_session::read");
  }

  // Send to all connections
  // shared_state_->send(beast::bufs_to_string(buf_.data()));

  // Clear the buf
  buf_.consume (buf_.size ());

  // Read another message
  ws_.async_read (
    buf_,
    boost::beast::bind_front_handler (
      &websocket_session::on_read,
      shared_from_this ()));
}


auto
websocket_session::send (const std::shared_ptr< const send_data_type >& ss) -> void
{
  // Post our work to the strand, this ensures
  // that the members of `this` will not be
  // accessed concurrently.
  size_pending_send_ += U3_CAST_INT64 (ss->size ());

  boost::asio::post (
    ws_.get_executor (),
    boost::beast::bind_front_handler (
      &websocket_session::on_send,
      shared_from_this (),
      ss));
}


auto
websocket_session::on_send (const std::shared_ptr< const send_data_type >& ss) -> void
{
  // Always add to queue
  send_queue_.push_back (ss);

  // Are we already writing?
  if (send_queue_.size () > 1)
  {
    return;
  }

  ws_.binary (true);
  // We are not currently writing, so send this immediately
  ws_.async_write (
    boost::asio::buffer (*send_queue_.front ()),
    boost::beast::bind_front_handler (
      &websocket_session::on_write,
      shared_from_this ()));
}


auto
websocket_session::on_write (
  boost::beast::error_code ec,
  std::size_t              bytes_transferred) -> void
{
  //  boost::ignore_unused (bytes_transferred);
  if (ec)
  {
    return u3beast_fail (ec, "websocket_session::write");
  }

  // Remove from the queue
  if (!send_queue_.empty ())
  {
    size_pending_send_ -= U3_CAST_INT64 (send_queue_.front ()->size ());

    ::libs::utility::checks::throw_if (
      size_pending_send_ < 0,
      U3_FORMAT ("invalid pending data size :{} :{}",
                 size_pending_send_.load (),
                 bytes_transferred));

    send_queue_.erase (send_queue_.begin ());
  }

  // Send the next message if any
  if (!send_queue_.empty ())
  {
    // ws_.binary (true);
    ws_.async_write (
      boost::asio::buffer (*send_queue_.front ()),
      boost::beast::bind_front_handler (
        &websocket_session::on_write,
        shared_from_this ()));
  }
}


auto
websocket_session::get_size_pending_send () const -> std::int64_t
{
  return size_pending_send_;
}
}   // namespace modules::mhttp::impl::beast
