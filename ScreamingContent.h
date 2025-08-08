#pragma once
#include "Page.h"

class ScreamingContentImpl : public Page::ContentImpl {

    std::shared_ptr<ContentImpl> p;

  public:
    ScreamingContentImpl(const std::shared_ptr<ContentImpl> &p) : p(p) {}

    std::string content() override {
        std::cout << "ScreamingContentImpl->";
        std::string str = p->content();

        for (auto &c : str) {
            if (c >= 'a' && c <= 'z') {
                c += 'A' - 'a';
            }
        }

        return str;
    }
};

class ScreamingContent : public Page {

  public:
    ScreamingContent(const Page &p)
        : Page(p, [&](std::shared_ptr<TitleImpl> &, std::shared_ptr<ContentImpl> &cont) {
              cont = std::make_shared<ScreamingContentImpl>(cont);
          }) {}
};
