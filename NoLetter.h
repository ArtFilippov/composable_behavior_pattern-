#pragma once
#include "Page.h"

class NoLetterImpl : public Page::TitleImpl, public Page::ContentImpl {
    char letter;
    std::shared_ptr<ContentImpl> c;
    std::shared_ptr<TitleImpl> t;

  public:
    NoLetterImpl(char letter, const std::shared_ptr<TitleImpl> &t, const std::shared_ptr<ContentImpl> &c)
        : letter(letter), c(c), t(t) {}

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
    NoLetter(char letter, const Page &p)
        : Page(p, [&](std::shared_ptr<TitleImpl> &tit, std::shared_ptr<ContentImpl> &cont) {
              auto noLetter = std::make_shared<NoLetterImpl>(letter, tit, cont);
              tit = noLetter;
              cont = noLetter;
          }) {}
};
