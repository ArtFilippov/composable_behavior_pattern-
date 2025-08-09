

// "Page.h"
#include <string>
#include <functional>
#include <iostream>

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
// "FriendlyTitle.h"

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

// "FriendlyContent.h"

class FriendlyContentImpl : public Page::ContentImpl {
  public:
    FriendlyContentImpl(const ContentImpl *p) : ContentImpl(p) {}

    ~FriendlyContentImpl() {
        std::cout << __PRETTY_FUNCTION__ << std::endl;
        delete ContentImpl::p;
    }

    std::string content() const override {
        std::cout << "FriendlyContentImpl->";
        std::string original = ContentImpl::p->content();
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

    void copyContent(Page::Impl &i) const override {
        std::cout << __PRETTY_FUNCTION__ << "->" << std::endl;
        ContentImpl::p->copyContent(i);
        i.content = new FriendlyContentImpl(i.content);
    };
};

class FriendlyContent : public Page {

  public:
    FriendlyContent(Page &&p)
        : Page(std::move(p), [&](Impl &impl) { impl.content = new FriendlyContentImpl(impl.content); }) {}
};

// "ScreamingTitle.h"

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

// "ScreamingContent.h"

class ScreamingContentImpl : public Page::ContentImpl {

  public:
    ScreamingContentImpl(const ContentImpl *p) : ContentImpl(p) {}

    ~ScreamingContentImpl() {
        std::cout << __PRETTY_FUNCTION__ << std::endl;
        delete ContentImpl::p;
    }

    std::string content() const override {
        std::cout << "ScreamingContentImpl->";
        std::string str = ContentImpl::p->content();

        for (auto &c : str) {
            if (c >= 'a' && c <= 'z') {
                c += 'A' - 'a';
            }
        }

        return str;
    }

    void copyContent(Page::Impl &i) const override {
        std::cout << __PRETTY_FUNCTION__ << "->" << std::endl;
        ContentImpl::p->copyContent(i);
        i.content = new ScreamingContentImpl(i.content);
    };
};

class ScreamingContent : public Page {

  public:
    ScreamingContent(Page &&p)
        : Page(std::move(p), [&](Impl &impl) { impl.content = new ScreamingContentImpl(impl.content); }) {}
};

// "NoLetter.h"

class NoLetterImpl : public Page::TitleImpl, public Page::ContentImpl {
    char letter;

  public:
    NoLetterImpl(char letter, const TitleImpl *t, const ContentImpl *c)
        : letter(letter), ContentImpl(c), TitleImpl(t) {}

    ~NoLetterImpl() {
        std::cout << __PRETTY_FUNCTION__ << std::endl;
        delete TitleImpl::p;
        delete ContentImpl::p;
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

    void copyTitle(Page::Impl &i) const override {
        std::cout << __PRETTY_FUNCTION__ << "->" << std::endl;
        TitleImpl::p->copyTitle(i);
        ContentImpl::p->copyContent(i);

        auto tc = new NoLetterImpl(letter, i.title, i.content);
        i.title = tc;
        i.content = new ContentImpl(tc);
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

// "JustPage.h"

class JustContentImpl : public Page::ContentImpl {

    std::string c;

  public:
    JustContentImpl(std::string c) : c(c) {}

    ~JustContentImpl() { std::cout << __PRETTY_FUNCTION__ << std::endl; }

    std::string content() const override {
        std::cout << "JustContentImpl";
        return c;
    }

    void copyContent(Page::Impl &i) const override {
        std::cout << __PRETTY_FUNCTION__ << std::endl;
        i.content = new JustContentImpl(c);
    };
};

class JustTitleImpl : public Page::TitleImpl, public Page::RenameImpl {

    mutable std::string t;

  public:
    JustTitleImpl(std::string t) : t(t) {}

    ~JustTitleImpl() { std::cout << __PRETTY_FUNCTION__ << std::endl; }

    std::string title() const override {
        std::cout << "JustTitleImpl";
        return t;
    }

    void rename(const std::string &name) const override {
        std::cout << "JustTitleImpl" << std::endl;
        t = name;
    }

    void copyTitle(Page::Impl &i) const override {
        std::cout << __PRETTY_FUNCTION__ << std::endl;
        auto tr = new JustTitleImpl(t);
        i.title = tr;
        i.rename = new RenameImpl(tr);
    };
};

class JustPage : public Page {

  public:
    JustPage(std::string title, std::string content)
        : Page([&](Impl &impl) {
              auto justTitleImpl = new JustTitleImpl(title);
              impl.title = justTitleImpl;
              impl.rename = new RenameImpl(justTitleImpl);
              impl.content = new JustContentImpl(content);
          }) {}
};

// "ContentRename.h"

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

// "main.cpp"

int main() {

    auto page = ScreamingContent(
        ScreamingTitle(FriendlyTitle(FriendlyContent(ContentRename("World", NoLetter('l', JustPage("Hello", "")))))));

    auto title = page.title();
    std::cout << " | title = " << title << std::endl;
    auto content = page.content();
    std::cout << " | content = " << content << std::endl;

    auto otherPage = page;
    otherPage.rename("Helooooooooooo");

    auto title2 = page.title();
    std::cout << " | original title = " << title2 << std::endl;

    auto title3 = otherPage.content();
    std::cout << " | new title = " << title3 << std::endl;
}

/* output
virtual Page::~Page()
virtual Page::~Page()
virtual Page::~Page()
virtual Page::~Page()
virtual Page::~Page()
virtual Page::~Page()
Page::title->ScreamingTitleImpl->FriendlyTitleImpl->NoLetterTitleImpl->JustTitleImpl | title = HE  <3
Page::content->ScreamingContentImpl->FriendlyContentImpl->ContentRenameImpl | content = W<3RLD
virtual void ScreamingTitleImpl::copyTitle(Page::Impl&) const->
virtual void FriendlyTitleImpl::copyTitle(Page::Impl&) const->
virtual void NoLetterImpl::copyTitle(Page::Impl&) const->
virtual void JustTitleImpl::copyTitle(Page::Impl&) const
virtual void JustContentImpl::copyContent(Page::Impl&) const
virtual void ScreamingContentImpl::copyContent(Page::Impl&) const->
virtual void FriendlyContentImpl::copyContent(Page::Impl&) const->
virtual void ContentRenameImpl::copyContent(Page::Impl&) const
Page::rename->ContentRenameImpl
Page::title->ScreamingTitleImpl->FriendlyTitleImpl->NoLetterTitleImpl->JustTitleImpl | original title = HE  <3
Page::content->ScreamingContentImpl->FriendlyContentImpl->ContentRenameImpl | new title = HEL<3<3<3<3<3<3<3<3<3<3<3
virtual Page::~Page()
virtual ScreamingTitleImpl::~ScreamingTitleImpl()
virtual FriendlyTitleImpl::~FriendlyTitleImpl()
virtual NoLetterImpl::~NoLetterImpl()
virtual JustTitleImpl::~JustTitleImpl()
virtual JustContentImpl::~JustContentImpl()
virtual ScreamingContentImpl::~ScreamingContentImpl()
virtual FriendlyContentImpl::~FriendlyContentImpl()
virtual ContentRenameImpl::~ContentRenameImpl()
virtual Page::~Page()
virtual ScreamingTitleImpl::~ScreamingTitleImpl()
virtual FriendlyTitleImpl::~FriendlyTitleImpl()
virtual NoLetterImpl::~NoLetterImpl()
virtual JustTitleImpl::~JustTitleImpl()
virtual JustContentImpl::~JustContentImpl()
virtual ScreamingContentImpl::~ScreamingContentImpl()
virtual FriendlyContentImpl::~FriendlyContentImpl()
virtual ContentRenameImpl::~ContentRenameImpl()
*/
