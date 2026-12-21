#pragma once
/**
\file       size.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
*/

namespace libs::events_gui::utils::impl
{
/// Тривиальная реализация интерфейса ISize
class Size : public ISize
{
  public:
  Size (ISize::value_type width = 0, ISize::value_type height = 0)
  {
    set (width, height);
  }

  virtual ISize::value_type
  get_width () const override
  {
    return info_.width_;
  }

  virtual ISize::value_type
  get_height () const override
  {
    return info_.height_;
  }

  virtual ISize::ptr
  clone () const override
  {
    Size* temp = new Size;
    temp->set (info_);
    return ISize::ptr (temp);
  }

  bool
  self_test () const
  {
    return info_.self_test ();
  }

  void
  reset ()
  {
    info_.reset ();
  }

  void
  set (ISize::value_type width, ISize::value_type height)
  {
    info_.width_  = width;
    info_.height_ = height;
    info_.self_test ();
  }

  void
  set (const Info& info)
  {
    info.self_test ();
    info_ = info;
    info_.self_test ();
  }

  protected:
  Info info_;   //<

  private:
  friend class boost::serialization::access;

#if (U3_ENABLED_BOOST_SERIALIZTION)
  template< class Archive >
  void
  serialize (Archive& arh, const std::uint32_t /* file_version */)
  {
    arh& U3_BOOST_SERIALIZE_MAKE_NVP ("olibsoevents_guioutilsoISize", ::libs::events_gui::utils::ISize);
    arh& BOOST_SERIALIZATION_NVP (info_);
  }
#endif
};


inline void
load (const pugi::xml_node& node, Size& res)
{
  res.reset ();

  pugi::xml_attribute width  = node.attribute ("width");
  pugi::xml_attribute height = node.attribute ("height");

  ::libs::utility::checks::throw_ifn (!width.empty (), "failde width not empty");
  ::libs::utility::checks::throw_ifn (!height.empty (), "height not empty");

  res.set (width.as_int (), height.as_int ());
}
}   // namespace libs::events_gui::utils::impl
