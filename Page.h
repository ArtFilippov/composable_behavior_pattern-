#pragma once

#include <string>
#include <memory>
#include <iostream>
#include <functional>

class Page {
  public:
    struct TitleImpl;
    struct ContentImpl;
    struct RenameImpl;
    struct Impl {
        const ContentImpl *content{nullptr};
        const TitleImpl *title{nullptr};
        const RenameImpl *rename{nullptr};
        Impl() {}
        Impl(Impl &&other) : content(other.content), title(other.title), rename(other.rename) {
            other.content = nullptr;
            other.title = nullptr;
            other.rename = nullptr;
        }
    };
    struct ContentImpl {
        const ContentImpl *const p;
        ContentImpl(const ContentImpl *p = nullptr) : p(p) {}
        virtual ~ContentImpl() = default;
        virtual std::string content() const { return p->content(); }
        virtual void copyContent(Impl &i) const {};
    };

    struct TitleImpl {
        const TitleImpl *const p;
        TitleImpl(const TitleImpl *p = nullptr) : p(p) {}
        virtual ~TitleImpl() = default;
        virtual std::string title() const { return p->title(); }
        virtual void copyTitle(Impl &i) const {};
    };
    struct RenameImpl {
        const RenameImpl *const p;
        RenameImpl(const RenameImpl *p = nullptr) : p(p) {}
        virtual ~RenameImpl() = default;
        virtual void rename(const std::string &name) const { return p->rename(name); }
        virtual void copyRename(Impl &i) const {};
    };

  private:
    mutable Impl impl;

  protected:
    Page(Page &&other, std::function<void(Impl &)> init) : Page(std::move(other)) { init(impl); }

    Page(std::function<void(Impl &)> init) { init(impl); }

  public:
    virtual ~Page() {
        std::cout << __PRETTY_FUNCTION__ << std::endl;
        if (impl.title) {
            delete impl.title;
        }

        if (impl.content) {
            delete impl.content;
        }

        if (impl.rename) {
            delete impl.rename;
        }
    }

    Page() = delete;

    Page(const Page &other) {
        other.impl.title->copyTitle(impl);
        other.impl.content->copyContent(impl);
        other.impl.rename->copyRename(impl);
    }

    Page(Page &&other) : impl(std::move(other.impl)) {}

    std::string content() const {
        std::cout << "Page::content->";
        return impl.content->content();
    }

    std::string title() const {
        std::cout << "Page::title->";
        return impl.title->title();
    }

    void rename(const std::string &name) const {
        std::cout << "Page::rename->";
        impl.rename->rename(name);
    }
};
