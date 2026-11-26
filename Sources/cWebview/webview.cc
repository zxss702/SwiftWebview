#define WEBVIEW_STATIC
#include "webview/webview.h"
#include "browser_tabs.h"
#include <string>
#include <cctype>

namespace {
bool background = false;
}

void webview_tabs_enable_background(void) { background = true; }
int webview_tabs_is_background(void) { return background; }

const char *webview_tabs_background_script(void) {
  // Do not let a background page start an OS location or print workflow.
  return R"JS(
    if (typeof Navigator !== "undefined")
      Object.defineProperty(Navigator.prototype, "geolocation", {value: undefined});
    Object.defineProperty(window, "print", {value: () => {}});
  )JS";
}

int webview_tabs_allows_navigation(const char *url) {
  if (!background) return true;
  if (!url) return false;
  std::string scheme;
  for (; *url && *url != ':' && scheme.size() < 6; ++url)
    scheme += static_cast<char>(std::tolower(static_cast<unsigned char>(*url)));
  return *url == ':' && (scheme == "https" || scheme == "http" ||
      scheme == "about" || scheme == "blob" || scheme == "data");
}
