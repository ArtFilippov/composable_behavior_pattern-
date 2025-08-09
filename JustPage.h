#pragma once
#include "Page.h"

class JustContentImpl : public Page::ContentImpl {

    std::string c;

  public:
    JustContentImpl(std::string c) : c(c) {}

    ~JustContentImpl() { std::cout << __PRETTY_FUNCTION__ << std::endl; }

    std::string content() const override {
        std::cout << "JustContentImpl";
        return c;
    }

    void copyContent(Page::Impl &i) const override {
        std::cout << __PRETTY_FUNCTION__ << std::endl;
        i.content = new JustContentImpl(c);
    };
};

class JustTitleImpl : public Page::TitleImpl, public Page::RenameImpl {

    mutable std::string t;

  public:
    JustTitleImpl(std::string t) : t(t) {}

    ~JustTitleImpl() { std::cout << __PRETTY_FUNCTION__ << std::endl; }

    std::string title() const override {
        std::cout << "JustTitleImpl";
        return t;
    }

    void rename(const std::string &name) const override {
        std::cout << "JustTitleImpl" << std::endl;
        t = name;
    }

    void copyTitle(Page::Impl &i) const override {
        std::cout << __PRETTY_FUNCTION__ << std::endl;
        auto tr = new JustTitleImpl(t);
        i.title = tr;
        i.rename = new RenameImpl(tr);
    };
};

class JustPage : public Page {

  public:
    JustPage(std::string title, std::string content)
        : Page([&](Impl &impl) {
              auto justTitleImpl = new JustTitleImpl(title);
              impl.title = justTitleImpl;
              impl.rename = new RenameImpl(justTitleImpl);
              impl.content = new JustContentImpl(content);
          }) {}
};
