#pragma once

#include <string>
#include <memory>
#include <iostream>
#include <functional>

class Page {
  public:
    class ContentImpl {
      public:
        virtual ~ContentImpl() = default;

        virtual std::string content() = 0;
    };

    class TitleImpl {
      public:
        virtual ~TitleImpl() = default;

        virtual std::string title() = 0;
    };

  private:
    std::shared_ptr<ContentImpl> contentImpl;
    std::shared_ptr<TitleImpl> titleImpl;

  protected:
    Page(const Page &other, std::function<void(std::shared_ptr<TitleImpl> &, std::shared_ptr<ContentImpl> &)> init)
        : Page(other) {
        init(titleImpl, contentImpl);
    }

    Page(std::function<void(std::shared_ptr<TitleImpl> &, std::shared_ptr<ContentImpl> &)> init) {
        init(titleImpl, contentImpl);
    }

  public:
    virtual ~Page() = default;

    std::string content() {
        std::cout << "Page::content->";
        return contentImpl->content();
    }

    std::string title() {
        std::cout << "Page::title->";
        return titleImpl->title();
    }
};
