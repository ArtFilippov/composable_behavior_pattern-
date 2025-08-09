#pragma once
#include "Page.h"

class ContentRenameImpl : public Page::ContentImpl, public Page::RenameImpl {

    mutable std::string c;

  public:
    ContentRenameImpl(std::string c) : c(c) {}

    ~ContentRenameImpl() { std::cout << __PRETTY_FUNCTION__ << std::endl; }

    std::string content() const override {
        std::cout << "ContentRenameImpl";
        return c;
    }

    void rename(const std::string &name) const override {
        std::cout << "ContentRenameImpl" << std::endl;
        c = name;
    }

    void copyContent(Page::Impl &i) const override {
        std::cout << __PRETTY_FUNCTION__ << std::endl;
        auto cr = new ContentRenameImpl(c);
        i.content = cr;
        i.rename = new RenameImpl(cr);
    };
};

class ContentRename : public Page {

  public:
    ContentRename(std::string content, Page &&p)
        : Page(std::move(p), [&](Impl &impl) {
              auto cr = new ContentRenameImpl(content);
              impl.content = cr;
              impl.rename = new RenameImpl(cr);
          }) {}
};
