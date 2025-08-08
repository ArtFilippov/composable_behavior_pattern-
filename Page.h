#pragma once

#include <string>
#include <memory>
#include <iostream>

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

    std::shared_ptr<ContentImpl> contentImpl;
    std::shared_ptr<TitleImpl> titleImpl;

  public:
    virtual ~Page() = default;

    std::string content() {
        std::cout << "Page::content->";
        if (!contentImpl) {
            return "";
        }
        return contentImpl->content();
    }

    std::string title() {
        std::cout << "Page::title->";
        if (!contentImpl) {
            return "";
        }
        return titleImpl->title();
    }
};
