#pragma once
#include "Page.h"

class FriendlyTitleImpl : public Page::TitleImpl {
  public:
    FriendlyTitleImpl(const TitleImpl *p) : TitleImpl(p) {}

    ~FriendlyTitleImpl() {
        std::cout << __PRETTY_FUNCTION__ << std::endl;
        delete TitleImpl::p;
    }

    std::string title() const override {
        std::cout << "FriendlyTitleImpl->";
        std::string original = p->title();
        std::string res = "";

        for (auto c : original) {
            if (c == 'o' || c == 'O') {
                res += "<3";
            } else {
                res += c;
            }
        }

        return res;
    }

    void copyTitle(Page::Impl &i) const override {
        std::cout << __PRETTY_FUNCTION__ << "->" << std::endl;
        TitleImpl::p->copyTitle(i);
        i.title = new FriendlyTitleImpl(i.title);
    };
};

class FriendlyTitle : public Page {

  public:
    FriendlyTitle(Page &&p) : Page(std::move(p), [&](Impl &impl) { impl.title = new FriendlyTitleImpl(impl.title); }) {}
};
