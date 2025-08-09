#pragma once
#include "Page.h"

class ScreamingTitleImpl : public Page::TitleImpl {

  public:
    ScreamingTitleImpl(const TitleImpl *p) : TitleImpl(p) {}

    ~ScreamingTitleImpl() {
        std::cout << __PRETTY_FUNCTION__ << std::endl;
        delete TitleImpl::p;
    }

    std::string title() const override {
        std::cout << "ScreamingTitleImpl->";
        std::string str = TitleImpl::p->title();

        for (auto &c : str) {
            if (c >= 'a' && c <= 'z') {
                c += 'A' - 'a';
            }
        }

        return str;
    }

    void copyTitle(Page::Impl &i) const override {
        std::cout << __PRETTY_FUNCTION__ << "->" << std::endl;
        TitleImpl::p->copyTitle(i);
        i.title = new ScreamingTitleImpl(i.title);
    };
};

class ScreamingTitle : public Page {

  public:
    ScreamingTitle(Page &&p)
        : Page(std::move(p), [&](Impl &impl) { impl.title = new ScreamingTitleImpl(impl.title); }) {}
};
