#include "Page.h"
#include "FriendlyTitle.h"
#include "FriendlyContent.h"
#include "ScreamingTitle.h"
#include "ScreamingContent.h"
#include "NoLetter.h"
#include "JustPage.h"
#include "ContentRename.h"

#define snew std::make_shared

int main() {
    // clang-format off
    auto page = ScreamingContent(
        ScreamingTitle(
            FriendlyTitle(
                FriendlyContent(
                    ContentRename(
                        "World",
                        NoLetter(
                            'l',
                            JustPage(
                                "Hello",
                                ""
                            )
                        )
                    )
                ) 
            )
        )
    );
    // clang-format on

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
