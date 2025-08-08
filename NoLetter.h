#pragma once
#include "Page.h"

class NoLetterImpl : public Page::TitleImpl, public Page::ContentImpl {
    char letter;
    std::shared_ptr<ContentImpl> c;
    std::shared_ptr<TitleImpl> t;

  public:
    NoLetterImpl(char letter, std::shared_ptr<Page> p) : letter(letter), c(p->contentImpl), t(p->titleImpl) {}

    std::string title() override {
        std::cout << "NoLetterTitleImpl->";
        std::string str = t->title();

        for (auto &c : str) {
            if (c == letter) {
                c = ' ';
            }
        }

        return str;
    };

    std::string content() override {
        std::cout << "NoLetterContentImpl->";
        std::string str = c->content();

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
    NoLetter(char letter, std::shared_ptr<Page> p) {
        auto impl = std::make_shared<NoLetterImpl>(letter, p);
        Page::contentImpl = impl;
        Page::titleImpl = impl;
    }
};
