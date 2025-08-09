#pragma once
#include "Page.h"

class NoLetterImpl : public Page::TitleImpl, public Page::ContentImpl {
    char letter;

  public:
    NoLetterImpl(char letter, const TitleImpl *t, const ContentImpl *c)
        : letter(letter), ContentImpl(c), TitleImpl(t) {}

    ~NoLetterImpl() {
        std::cout << __PRETTY_FUNCTION__ << std::endl;
        delete ContentImpl::p;
        delete TitleImpl::p;
    }

    std::string title() const override {
        std::cout << "NoLetterTitleImpl->";
        std::string str = TitleImpl::p->title();

        for (auto &c : str) {
            if (c == letter) {
                c = ' ';
            }
        }

        return str;
    };

    std::string content() const override {
        std::cout << "NoLetterContentImpl->";
        std::string str = ContentImpl::p->content();

        for (auto &c : str) {
            if (c == letter) {
                c = ' ';
            }
        }

        return str;
    };
};

class NoLetter : public Page {

  public:
    NoLetter(char letter, Page &&p)
        : Page(std::move(p), [&](Impl &impl) {
              auto noLetter = new NoLetterImpl(letter, impl.title, impl.content);
              impl.title = noLetter;
              impl.content = new ContentImpl(noLetter);
          }) {}
};
