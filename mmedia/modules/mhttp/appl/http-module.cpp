/**
\file       http-module.cpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
*/
// #define U3_DBG_LOG_LEVEL_ENABLE
#include "-http-module-includes-int.hpp"
#include "-http-module-syn.hpp"
#include "http-module.hpp"

namespace modules::mhttp::appl
{
HttpModule::HttpModule ()
{
  U3_CALL_TRACE_DBG;
  try
  {
    isys_ = ::libs::iproperties::helpers::get_shared_prop_os ();

    auto iappl { isys_->get_paths_lockfree () };

    resource_loader_ = std::make_shared< syn::Loader > (::libs::iproperties::xml::InitLoaderInfo (iappl));
    module_id_       = ::libs::ilink::consts::id_http;
    shared_state_    = std::make_shared< WebSharedState > ();
  }
  catch (const std::exception& excpt)
  {
    U3_LOG_HTTP_EXCEPT ("what:{}", excpt.what ());
  }
}


auto
HttpModule::check_process () -> void
{
}


auto
HttpModule::delete_rw_copy () -> void
{
  if (!temp_folder_.empty ())
  {
    //  Удаляем старые временные данные.
    if (::libs::utility::files::is_folder (temp_folder_))
    {
      ::libs::utility::files::delete_folder (temp_folder_);
    }
    temp_folder_.clear ();
  }
}


auto
HttpModule::prepare_resources () -> void
{
  delete_rw_copy ();
  create_rw_copy ();
}


auto
HttpModule::create_rw_copy () -> void
{
  auto       iappl { isys_->get_paths_lockfree () };
  const auto temppath { iappl->get_path (libs::iproperties::appl_paths::Paths::temp) };

  temp_folder_ = ::libs::utility::files::make_path (temppath, std::string (consts::temp_folder_name));

  U3_LOG_HTTP_MARK ("copy http resources to a temporary folder:{}", temp_folder_);
  ::libs::iproperties::xml::helpers::copy_files (
    *resource_loader_,
    libs::iproperties::appl_paths::Paths::templates_http_module,
    "",
    temp_folder_);
}


auto
HttpModule::process_change_state_process (syn::ChangeStateProcessEvent::raw_ptr props) -> void
{
  U3_CALL_TRACE_DBG;
  try
  {
    if (!props->is_start ())
    {
      U3_LOG_HTTP_MARK ("stop http module");
      stop_http_server ();
      stop_module_ = true;
    }
    else
    {
      U3_LOG_HTTP_MARK ("start http module");
      // stop_http_server ();
      start_http_server ();
    }
  }
  catch (const std::exception& excpt)
  {
    U3_LOG_HTTP_EXCEPT ("what:{}", excpt.what ());
  }
}


auto
HttpModule::process_zip_data_event (syn::ZipDataEvent::raw_ptr props) -> void
{
  try
  {
    auto       buf { props->get_zip () };
    const auto sending_size { shared_state_->get_size_pending_send () };

    if (sending_size >= consts::max_size_sending_data)
    {
      const auto now { std::chrono::high_resolution_clock::now () };

      skip_state_.skip_send_bytes_ += sending_size;
      ++skip_state_.skip_send_request_;
      if (now - skip_state_.last_send_time_ >= consts::skip_data_timeout_info)
      {
        skip_state_.last_send_time_ = now;
        U3_LOG_HTTP_WRN ("max size limit send size:{} max_size_sending_data:{}", sending_size, consts::max_size_sending_data);
        U3_LOG_HTTP_WRN ("max size limit send skip:{} skip_send_bytes:{}", skip_state_.skip_send_request_, skip_state_.skip_send_bytes_);
      }

      ::libs::utility::checks::throw_if (
        U3_CAST_INT64 (buf.size ()) > consts::max_size_sending_data,
        U3_FORMAT ("max sending size too small :{} :{}",
                   buf.size (),
                   consts::max_size_sending_data));
      return;
    }

    const auto  off_data { helpers::get_offset_iframe (buf.data ()) };
    const auto& source_id { props->get_id () };
    auto        tempbuf { std::vector< char > { buf.data (), buf.data () + buf.size () } };

    ::libs::utility::checks::throw_if (off_data > 255, U3_FORMAT ("off_data > 255 :{}", off_data));
    ::libs::utility::checks::throw_if (U3_CAST_INT32 (source_id.length ()) > off_data, U3_FORMAT ("source_id.length :{} > off_data :{}", source_id.length (), off_data));
    ::libs::utility::checks::throw_if (source_id.length () > 253, U3_FORMAT ("source_id.length :{} > 253", source_id.length ()));

    constexpr std::uint32_t count_sizes { 2 };

    tempbuf[0] = off_data;
    tempbuf[1] = source_id.length ();
    std::ranges::copy (source_id, tempbuf.data () + count_sizes);
    shared_state_->broadcast_send (std::move (tempbuf));
  }
  catch (const std::exception& excpt)
  {
    U3_LOG_HTTP_EXCEPT ("what:{}", excpt.what ());
  }
}


auto
HttpModule::debug () -> void
{
}


auto
HttpModule::process_http_request (
  const std::string& req,
  const std::string& body) -> HttpModule::process_res_type
{
  // events
  if (std::regex_match (req, std::regex ("^/string$")))
  {
    return process_request_event (req, body);
  }
#ifdef U3_DISABLE_AS_0_FOR_CLANG_TIDY
  // runtime data
  if (std::regex_match (req, std::regex ("^/mem_resource.*")))
  {
    return process_request_memory (req, body);
  }
#endif
  // files
  return process_request_file (req, body);
}


auto
HttpModule::process_request_event_debug (
  const std::string& id_event,
  const std::string& content,
  const std::string& id_data) -> bool
{
  if ("libs/events_http/events/mem-resource-http-event" == id_event)
  {
    return false;
  }
  if (::libs::events_msg::events::GetEventsFromBase::gen_get_mid () == id_event)
  {
    // return true;
  }
  return false;
}


auto
HttpModule::process_request_event (
  const std::string&,
  const std::string& body) -> HttpModule::process_res_type
{
  U3_CALL_TRACE_INFO_DBG ("{}", body);
  syn::http::status bstatus { syn::http::status::ok };
  std::string       mime { "text/plain" };
  std::string       content;
  std::string       id_event;
  std::string       event_data;

  try
  {
    content = helpers::http2json (body);

    std::stringstream           strcontent (content);
    boost::property_tree::ptree pt;

    boost::property_tree::read_json (strcontent, pt);

    const auto url_id_event { pt.get< std::string > ("id_event", "/libs/events/event") };
    const auto id_data { pt.get< std::string > ("id_data", "xml") };
    const auto url_xml_event { pt.get< std::string > ("event") };
    const auto request_txt { pt.get< std::string > ("id_request", "request") };
    const auto request { ::libs::link::details::to_request (request_txt) };
    const auto xml_type_data { "xml" == id_data ? true : false };

    ::libs::utility::checks::throw_if (
      false == helpers::url_decode (url_id_event, id_event),
      U3_FORMAT (":{}", url_id_event));

    ::libs::utility::checks::throw_if (
      false == helpers::url_decode (url_xml_event, event_data),
      U3_FORMAT (":{}", url_xml_event));

    const auto dbg_enable { process_request_event_debug (id_event, content, id_data) };
    if (dbg_enable)
    {
      U3_LOG_HTTP_DEV ("request:{} url_id_event:{} id_event:{}", ::libs::link::details::to_string (request), url_id_event, id_event);
      U3_LOG_HTTP_DEV ("event_data:{} xml_type_data:{}", event_data, xml_type_data);
    }

    auto idemons { ::libs::iproperties::helpers::cast_prop_demons () };
    auto events_base { idemons->get_events_lockfree () };
    auto recv_event { events_base->impl ()->get (id_event) };

    ::libs::utility::checks::throw_if (false == (bool) recv_event, U3_FORMAT ("null decode event {}", id_event));

    ::libs::utility::checks::throw_if (
      id_event != recv_event->get_mid (),
      U3_FORMAT ("{} {}",
                 id_event,
                 recv_event->get_mid ()));

    if (syn::Calls::generate == request)
    {
      // запрос на генерацию события (в данном случае это http клиент, поэтому на генерацию xml схемы события) удовлетворяем сразу
      ::libs::utility::checks::assert_soft (!xml_type_data, U3_FORMAT ("boost serialization forbiden {}", url_id_event));
      // content = xml_type_data ? ::libs::iproperties::helpers::event2xml (recv_event) : recv_event->save_json ();
      content = recv_event->save_json ();
    }
    else
    {
      if (!event_data.empty ())
      {
#if (U3_ENABLED_BOOST_SERIALIZTION)
        if (xml_type_data)
        {
          ::libs::utility::checks::throw_if (
            false == ::libs::iproperties::helpers::xml2event (event_data, recv_event),
            U3_FORMAT ("{}", event_data));
        }
        else
        {
          recv_event->load_json (event_data);
        }
#else
        ::libs::utility::checks::assert_soft (!xml_type_data, U3_FORMAT ("boost serialization forbiden {} {}", url_id_event, event_data));
        recv_event->load_json (event_data);
#endif
      }

      syn::IEvent::ptr send_event;
      //  Если сообщение можно обработать внутри htpp сервера делаем это без пересылки в другие модули.
      auto ffinger = int_catch_funcs_.find (recv_event->get_mid ());
      if (int_catch_funcs_.end () != ffinger)
      {
        send_event = ffinger->second (recv_event, true, current_seq_);
      }
      if (!send_event)
      {
        // Иначе пересылаем сообщение в основной модуль системы при этом запросы всегда синхронные
        const auto sync = (request == syn::Calls::request) ? syn::CallSyncs::sync : syn::CallSyncs::async;
        send_event      = links_[syn::mids::http2appl]->send_msg (recv_event, { .sync_ = sync, .req_ = request });
      }

      content.clear ();
      if (send_event)
      {
#if (U3_ENABLED_BOOST_SERIALIZTION)
        content = xml_type_data ? ::libs::iproperties::helpers::event2xml (send_event) : send_event->save_json ();
#else
        ::libs::utility::checks::assert_soft (!xml_type_data, "boost serialization forbiden");
        content = send_event->save_json ();
#endif
      }
      if (dbg_enable)
      {
        U3_LOG_HTTP_DEV ("content:{}", content);
      }
    }
  }
  catch (const std::exception& excpt)
  {
    U3_LOG_HTTP_EXCEPT ("what:{} id_event:{}", excpt.what (), id_event);
    U3_LOG_HTTP_MARK ("event_data:{}", event_data);
    content.clear ();
    bstatus = syn::http::status::internal_server_error;
  }
  return { std::vector< char > (content.begin (), content.end ()), mime, bstatus };
}


auto
HttpModule::process_request_file (
  const std::string& req,
  const std::string& body) -> HttpModule::process_res_type
{
  lock_type lock { mtx_ };

  impl::beast::handler_data_type::value_type mem;
  syn::http::status                          bstatus { syn::http::status::ok };

  std::string mime { "text/html" };
  auto        req_path { req.substr (0, req.find ('?')) };

  if ("/" == req_path)
  {
    req_path = consts::index_html_id;
  }

  std::string full_path;

  try
  {
    full_path = ::libs::utility::files::make_path (std::string (consts::temp_folder_name), req_path);

    auto       iappl { isys_->get_paths_lockfree () };
    const auto dir_path { iappl->get_path (::libs::iproperties::appl_paths::Paths::temp) };
    const auto file_path { ::libs::utility::files::make_path (dir_path, full_path) };

    ::libs::utility::files::load_file2mem (file_path, mem);
    if (mem.empty ())
    {
      bstatus = syn::http::status::not_found;
    }
    else
    {
      const auto ext = std::filesystem::path (file_path).extension ();
      mime           = helpers::file_ext2mime (ext.string ());
    }
  }
  catch (const std::exception& excpt)
  {
    U3_LOG_HTTP_EXCEPT ("what:{}", excpt.what ());
    bstatus = syn::http::status::bad_request;
  }
  return { mem, mime, bstatus };
}


auto
HttpModule::start_http_server () -> void
{
  U3_CALL_TRACE;

  prepare_resources ();
  debug ();

  impl_state_.impl_thread_ = std::thread (
    [this] () -> void {
      U3_CALL_TRACE;
      try
      {
        const auto address { boost::asio::ip::make_address ("0.0.0.0") };
        const auto endpoint { boost::asio::ip::tcp::endpoint { address, consts::port } };

        impl_state_.impl_ = std::make_shared< impl::beast::listener > (
          impl_state_.ioc_,
          impl_state_.ctx_,
          endpoint,
          modules::mhttp::impl::beast::handler_func_type (
            [this] (auto&& ph1, auto&& ph2) {
              return process_http_request (std::forward< decltype (ph1) > (ph1), std::forward< decltype (ph2) > (ph2));
            }),
          shared_state_);

        impl_state_.impl_->run ();
        impl_state_.work_threads_.reserve (consts::count_work_threads);

        for (auto i = consts::count_work_threads; i > 0; --i)
        {
          impl_state_.work_threads_.emplace_back (
            [this] -> void {
              try
              {
                impl_state_.ioc_.run ();
              }
              catch (const std::exception& excpt)
              {
                U3_LOG_HTTP_EXCEPT ("what:{}", excpt.what ());
              }
            });
        }

        impl_state_.ioc_.run ();
      }
      catch (const std::exception& excpt)
      {
        U3_LOG_HTTP_EXCEPT ("what:{}", excpt.what ());
      }
    });

  impl_ssl_state_.impl_thread_ = std::thread (
    [this] () -> void {
      try
      {
        U3_CALL_TRACE;
        const auto address { boost::asio::ip::make_address ("0.0.0.0") };
        const auto endpoint { boost::asio::ip::tcp::endpoint { address, consts::ssl_port } };

        // This holds the self-signed certificate used by the server
        load_server_certificate (impl_ssl_state_.ctx_);

        impl_ssl_state_.impl_ = std::make_shared< impl::beast::listener > (
          impl_ssl_state_.ioc_,
          impl_ssl_state_.ctx_,
          endpoint,
          modules::mhttp::impl::beast::handler_func_type (
            std::bind (&HttpModule::process_http_request, this, std::placeholders::_1, std::placeholders::_2)),
          shared_state_);

        impl_ssl_state_.impl_->run ();
        impl_ssl_state_.work_threads_.reserve (consts::count_work_threads);

        for (auto i = consts::count_work_threads; i > 0; --i)
        {
          impl_ssl_state_.work_threads_.emplace_back (
            [this] {
              try
              {
                impl_ssl_state_.ioc_.run ();
              }
              catch (const std::exception& excpt)
              {
                U3_LOG_HTTP_EXCEPT ("what:{}", excpt.what ());
              }
            });
        }

        impl_ssl_state_.ioc_.run ();
      }
      catch (const std::exception& excpt)
      {
        U3_LOG_HTTP_EXCEPT ("what:{}", excpt.what ());
      }
    });
}


auto
HttpModule::stop_http_server () -> void
{
  U3_CALL_TRACE;
  skip_state_.reset ();

  U3_XLOG_DEV ("stop http server");
  if (impl_state_.impl_)
  {
    impl_state_.ioc_.stop ();
    U3_XLOG_DEV ("wait stop impl http thread");
    impl_state_.impl_thread_.join ();
  }

  U3_XLOG_DEV ("stop ssl http server");
  if (impl_ssl_state_.impl_)
  {
    impl_ssl_state_.ioc_.stop ();
    U3_XLOG_DEV ("wait stop impl http thread");
    impl_ssl_state_.impl_thread_.join ();
  }
}
}   // namespace modules::mhttp::appl
