# Tests
Run the dependency-free ranking unit tests on any C++11 compiler:
```sh
c++ -std=c++11 -Wall -Wextra -Werror tests/ranking_test.cpp -o /tmp/current-ranking-test
/tmp/current-ranking-test
```
Device integration checks pending: refresh each feed, cache across restart, open one article twice (only one learning event), explicit feedback, interest reset, save and unsave, network failure, and offline operation.

Story heuristic tests: `c++ -std=c++11 -Wall -Wextra -Werror tests/stories_test.cpp -o /tmp/current-stories-test && /tmp/current-stories-test`.
