# CHESS++: CSE OOP syllabus-to-code map

This document maps the syllabus to the actual project. It distinguishes concepts that are implemented in the **chess application** from concepts shown in the additional **OOP Concept Lab** (main menu option 9), and from topics that are better explained in the viva rather than forced into the chess engine.

## Status key

- **CORE**: implemented in the real chess application.
- **LAB**: demonstrated by executable code in `src/OOPConceptLab.cpp`.
- **REPORT**: mostly a design/theory explanation; give the example during the viva.
- **NOT NEEDED**: not implemented because adding it would be artificial or harmful to the design.

## 1. Introduction to OOP: Lab 01

| No. | Syllabus topic | Where/how to demonstrate it | Status |
|---:|---|---|---|
| 1 | Real-world problems and object-oriented modeling | Model a chess game using `Game`, `Board`, `ChessPiece`, `Move`, `Renderer`, and `SaveManager`. | CORE |
| 2 | Object-oriented programming | The application splits state and behavior among classes rather than one large procedural function. | CORE |
| 3 | Characteristics of OOP | Show encapsulation in `Board`, abstraction in `Renderer`, inheritance in `ConsoleRenderer`, and polymorphism through virtual methods. | CORE |
| 4 | Bottom-up approach | Small piece/move/board objects are combined into a `Game`, then into `App`. Explain this design path; construction order need not match source file order. | REPORT |
| 5 | Procedural vs OOP | Contrast one giant function that owns all chess state with the actual class-based design. | REPORT |
| 6 | Basic concepts of OOP | The real game and the OOP Concept Lab together cover classes, objects, encapsulation, inheritance, and polymorphism. | CORE + LAB |
| 7 | Objects | `Game game_`, `Scoreboard scoreboard_`, `Board board_`, and `ChessPiece` values are objects. | CORE |
| 8 | Identity, attributes, behavior | A `ChessPiece` has type/color and methods; distinct `LabPlayer` instances are separate objects with their own name/rating. | CORE + LAB |
| 9 | Classes | Headers in `include/` declare the major project classes. | CORE |
| 10 | Encapsulation | `Board`, `Game`, `Scoreboard`, and `LabPlayer` keep implementation state private. | CORE + LAB |
| 11 | Data hiding / information hiding | `Board::squares_` and `Game::moves_` are private; public methods define controlled access. | CORE |
| 12 | Abstraction | `Renderer` declares the interface; `ConsoleRenderer` handles terminal display. `SaveManager` hides persistence details. | CORE |
| 13 | Inheritance | `ConsoleRenderer : public Renderer`; `DemoPiece : public DemoEntity`. | CORE + LAB |
| 14 | Polymorphism | Calls through `Renderer` or `DemoEntity` interfaces dispatch to overridden derived methods. | CORE + LAB |
| 15 | Specifying a class | See `include/ChessPiece.h`, `include/Board.h`, and the class examples in `src/OOPConceptLab.cpp`. | CORE + LAB |
| 16 | Data members / member functions | For example, `Board` data members and methods; `LabPlayer` name/rating fields and accessors. | CORE + LAB |
| 17 | `private`, `public`, `protected` | `private`/`public` appear throughout; `protected` appears in `Person`, `RatedPlayer`, and `ClubMember`. | CORE + LAB |
| 18 | Creating objects | `App` creates/owns `Game` and `Scoreboard`; the lab creates several `LabPlayer` objects. | CORE + LAB |
| 19 | Accessing members | Dot operator on owned objects and `->` through pointers/smart pointers are used in normal application code. | CORE |
| 20 | Member functions defined inside a class | Inline getters and short methods in headers, including `ChessPiece::type()` and `ScoreEntry::points()`. | CORE |
| 21 | Member functions defined outside a class | Implementations use `ClassName::function()` in `.cpp` files, such as `Board::makeMove()`. | CORE |
| 22 | Scope resolution operator `::` | Used by out-of-class implementations and static functions such as `ChessPiece::fromFen()`. | CORE |
| 23 | Inline member functions | Small definitions inside class declarations are implicitly inline. | CORE |
| 24 | Characteristics of member functions | Public/private access, `const` getters, instance functions, and static functions appear throughout. | CORE |
| 25 | Object/member-function memory | Objects store their data; member-function code is shared. `sizeof` can be inspected during viva; the lab also displays object count. | CORE + LAB |
| 26 | C++ programs using classes | The whole application is a class-based C++17 program. | CORE |
| 27 | Dot operator `.` | Examples include `game_.board()`, `board_.at(...)`, and `player.rating()`. | CORE |
| 28 | Basic input/output `<<` and `>>` | Standard stream insertion/extraction is used throughout; the OOP lab additionally overloads both operators for `LabPlayer`. | CORE + LAB |

## 2. Functions of Classes: Lab 02

| No. | Syllabus topic | Where/how to demonstrate it | Status |
|---:|---|---|---|
| 29 | Functions of classes | See all class member methods; `Game` and `Board` are the best examples. | CORE |
| 30 | Nesting of member functions | `Game::status()` calls other member functions such as `canClaimDraw()`; `Game::pgn()` uses other game-state methods. | CORE |
| 31 | Arrays of objects | `Board` uses `std::array<ChessPiece, 64>`; the OOP lab also declares an array of `LabPlayer` objects. | CORE + LAB |
| 32 | Objects as function arguments | Examples include `Game::playMove(const Move&)` and `showPlayer(const LabPlayer&)`. | CORE + LAB |
| 33 | Friend functions | `operator<<`, `operator>>`, and `showMatchSummary()` are friends of `LabPlayer`. | LAB |
| 34 | Forward declaration of classes | `OOPConceptLab.cpp` forward-declares `LabPlayer`, `MatchNote`, and `DemoPiece` before their definitions. | LAB |
| 35 | One friend function accessing two classes | `showMatchSummary()` is declared a friend in both `LabPlayer` and `MatchNote`; it reads private members from both. | LAB |
| 36 | Returning objects from functions | `makePracticePlayer()` returns a `LabPlayer`; `ChessPiece::fromFen()` also returns a piece object/value. | CORE + LAB |
| 37 | Friendly/friend functions | See the friend declarations and implementation of `showMatchSummary()` and stream operators in `src/OOPConceptLab.cpp`. | LAB |

## 3. Constructors and destructors: Lab 04

| No. | Syllabus topic | Where/how to demonstrate it | Status |
|---:|---|---|---|
| 38 | Constructors and destructors | `ChessPiece`, `Board`, `Game`, `Renderer`, and `LabPlayer` demonstrate object lifetime. | CORE + LAB |
| 39 | Constructors | `ChessPiece` and `LabPlayer` initialize valid object state. | CORE + LAB |
| 40 | Default constructor | `ChessPiece()` and `Board()`; `LabPlayer()` delegates to its parameterized constructor. | CORE + LAB |
| 41 | Parameterized constructor | `ChessPiece(PieceType, Color)` and `LabPlayer(std::string, int)`. | CORE + LAB |
| 42 | Explicit and implicit constructor calls | `explicit LabPlayer(int)` prevents unintended implicit integer conversion; direct initialization is shown in the lab. | LAB |
| 43 | Constructor overloading | `LabPlayer()` / `LabPlayer(int)` / `LabPlayer(std::string, int)` form overloads. `ChessPiece` has default and parameterized constructors. | CORE + LAB |
| 44 | Function overloading | `LabPlayer::setRating(int)` and `setRating(string)`; `ratingLabel` also has overloads. | LAB |
| 45 | Constructors with default arguments | `LabPlayer(std::string, int = 1200)` and `MatchNote` have default arguments. | LAB |
| 46 | Default constructor vs default-argument constructor | The lab has a distinct `LabPlayer()` plus a separate parameterized constructor with `rating = 1200`. | LAB |
| 47 | Copy constructor | `LabPlayer(const LabPlayer&)`; the game also copies `Board` values for safe move testing. | CORE + LAB |
| 48 | Copy constructor using references | `LabPlayer(const LabPlayer& other)` receives its source by const reference. | LAB |
| 49 | Copy initialization vs assignment | `LabPlayer copied(namedPlayer)` versus `assignedPlayer = ratingOnly`. | LAB |
| 50 | Overloaded assignment operator | `LabPlayer::operator=(const LabPlayer&)`. | LAB |
| 51 | Dynamic constructors | Not needed in the chess model; STL containers manage dynamic storage. Explain this distinction rather than allocating raw arrays inside a chess object. | NOT NEEDED |
| 52 | Dynamic allocation with `new` | `App` creates its renderer dynamically and immediately stores it in a `std::unique_ptr`. The lab uses `std::make_unique`. | CORE + LAB |
| 53 | Dynamic deallocation with `delete` | `std::unique_ptr` calls deletion automatically. Manual `delete` is intentionally avoided because RAII prevents leaks. | CORE + LAB |
| 54 | Destructors | `Renderer` and `DemoEntity` have virtual destructors; `LabPlayer` updates its live-object count in its destructor. | CORE + LAB |
| 55 | Destructor rules/characteristics | Virtual base-class destructors allow cleanup through base pointers. | CORE + LAB |
| 56 | Destructor invocation/object destruction | The `unique_ptr` destroys its derived object automatically when it leaves scope. | LAB |
| 57 | Memory management with constructors/destructors | RAII through `unique_ptr`; constructors establish object state and destructors release lifetime-managed resources. | CORE + LAB |

## 4. Inheritance: Lab 05

| No. | Syllabus topic | Where/how to demonstrate it | Status |
|---:|---|---|---|
| 58 | Inheritance | `ConsoleRenderer` inherits from `Renderer`; the OOP lab adds a separate teaching example. | CORE + LAB |
| 59 | Base and derived classes | `Renderer` / `ConsoleRenderer`, `DemoEntity` / `DemoPiece`. | CORE + LAB |
| 60 | Code reuse through inheritance | `ConsoleRenderer` implements a shared interface instead of changing the app's menu/session code. | CORE |
| 61 | Inheritance syntax | See `class ConsoleRenderer : public Renderer` in `include/Renderer.h`. | CORE |
| 62 | Public/protected/private inheritance visibility | Public inheritance is used in the production renderer; the lab includes public, protected, and private inheritance examples using `PublicMode`, `ProtectedMode`, and `PrivateMode`. | CORE + LAB |
| 63 | Types of inheritance | The OOP lab demonstrates single (`DemoPiece`), multilevel/hierarchical structure through the player hierarchy, multiple and hybrid inheritance in `TournamentPlayer`. | LAB |
| 64 | Single, multiple, multilevel, hierarchical, hybrid inheritance | `DemoPiece`, `RatedPlayer`, `ClubMember`, and `TournamentPlayer` provide compact examples. | LAB |
| 65 | Diamond problem | `TournamentPlayer` inherits through `RatedPlayer` and `ClubMember`, which both virtually inherit `Person`. | LAB |
| 66 | Ambiguity in inheritance | Virtual `Person` inheritance shares the common base and avoids duplicate `name_` members in the derived object. | LAB |
| 67 | Virtual inheritance | `class RatedPlayer : virtual public Person` and `class ClubMember : virtual public Person`. | LAB |

## 5A. Advanced inheritance: Lab 06

| No. | Syllabus topic | Where/how to demonstrate it | Status |
|---:|---|---|---|
| 68 | Advanced inheritance, `this`, operators and polymorphism | Covered by the OOP lab plus the real `Renderer` hierarchy and `ChessPiece::operator==`. | CORE + LAB |
| 69 | Hybrid inheritance | The `TournamentPlayer` example combines multiple paths from the common `Person` base. | LAB |
| 70 | Private inheritance | Demonstrated by `PrivateMode` in the OOP lab; intentionally not used for the main renderer hierarchy. | LAB |
| 71 | Constructors/destructors in inheritance | `TournamentPlayer`, `RatedPlayer`, `ClubMember`, and `Person` define constructors/destructors. | LAB |
| 72 | Construction/destruction order | `LifetimeBase` and `LifetimeDerived` print construction/destruction order in the OOP lab. | LAB |
| 73 | Base-class constructor in a derived class | Derived constructors explicitly initialize `Person(name)` in the virtual-base example; `LifetimeDerived` also shows base-before-derived construction. | LAB |
| 74 | Constructor calls in multiple inheritance | `TournamentPlayer` initializes both `RatedPlayer` and `ClubMember`. | LAB |
| 75 | Base/derived constructor combinations | See the `TournamentPlayer` constructor initializer list and the printed lifetime example. | LAB |
| 76 | Function overriding | `ConsoleRenderer` overrides the pure virtual methods of `Renderer`; `DemoPiece` overrides `description()`. | CORE + LAB |
| 77 | Static member functions and inheritance | Static methods exist in the core; `RatedPlayer::classLabel()` is accessed through `TournamentPlayer::classLabel()` in the OOP lab. | CORE + LAB |
| 78 | Functions that are not inherited | Constructors and assignment operators are not automatically inherited in the same way as ordinary member functions; explain with `LabPlayer` constructor overloads. | REPORT |
| 79 | Virtual base classes | `Person` is a virtual base for both `RatedPlayer` and `ClubMember`. | LAB |
| 80 | Friend classes | `ProfileInspector` is a friend of `LabPlayer` and reads its private rating. | LAB |
| 81 | Friend functions in inheritance | `revealDerivedToken()` is declared as a friend of derived class `DemoPiece` and reads that class's private data. | LAB |

## 5B. The `this` pointer

| No. | Syllabus topic | Where/how to demonstrate it | Status |
|---:|---|---|---|
| 82 | The `this` pointer | `LabPlayer::setName()` and `setRating()` return `*this`. | LAB |
| 83 | Accessing current members using `this` | `return *this` uses the current object; an explicit `this->rating_` could be shown if needed. | LAB |
| 84 | Returning current object with `*this` | `setName()` and `setRating(int)` return `LabPlayer&` referring to `*this`. | LAB |
| 85 | Cascading member calls | `namedPlayer.setName("Karan").setRating(1700)`. | LAB |
| 86 | Limitations of `this` | It is available in non-static member functions, not static member functions; this is a viva explanation rather than a game feature. | REPORT |

## 5C. Operator overloading

| No. | Syllabus topic | Where/how to demonstrate it | Status |
|---:|---|---|---|
| 87 | Operator overloading | `ChessPiece::operator==` compares two chess pieces; the lab adds assignment and stream operators. | CORE + LAB |
| 88 | Rules of operator overloading | Operators keep their normal precedence/arity; at least one operand of an overloaded operator must be a user-defined type. Explain in viva. | REPORT |
| 89 | Operators as functions | `operator==`, `operator=`, `operator<<`, and `operator>>` are operator functions. | CORE + LAB |
| 90 | Member-function operator overloading | `ChessPiece::operator==` and `LabPlayer::operator=`. | CORE + LAB |
| 91 | Friend/non-member operator overloading | `operator<<` and `operator>>` are non-member friends of `LabPlayer`. | LAB |
| 92 | Addition before operator overloading | Demonstrate with a basic explanation or use regular integer addition for scores; no custom `+` is required in chess. | REPORT |
| 93 | Binary operator overloading | `==` and assignment are binary operators in the current code. | CORE + LAB |
| 94 | Binary `+` overloading | Not added because adding players or pieces with `+` has no natural meaning. | NOT NEEDED |
| 95 | Binary `-` overloading | Not added for the same reason; use named functions for material and score calculations. | NOT NEEDED |
| 96 | Different operand types | Not needed for the domain; use explicit conversion/parsing functions instead of unusual mixed-type operators. | NOT NEEDED |
| 97 | Unary operator overloading | Not needed in the chess domain. | NOT NEEDED |
| 98 | Unary minus overloading | Not needed; it would not improve chess readability. | NOT NEEDED |
| 99 | Prefix increment overloading | Not needed; move number and counters have explicit semantics. | NOT NEEDED |
| 100 | Comparison operator overloading | `ChessPiece::operator==`; compare ratings or score entries with named functions unless there is a clear meaning for the operator. | CORE |
| 101 | Input operator `>>` overloading | Friend `operator>>` reads a simple `name|rating` record into a `LabPlayer`. | LAB |
| 102 | Output operator `<<` overloading | Friend `operator<<` formats a `LabPlayer`. | LAB |
| 103 | Operators that cannot be overloaded | Explain in viva (for example, `.` and `::` cannot be overloaded); no code feature is needed. | REPORT |

## 5D. Pointers and polymorphism

| No. | Syllabus topic | Where/how to demonstrate it | Status |
|---:|---|---|---|
| 104 | Pointers to objects | `std::unique_ptr<Renderer>` stores a dynamically created renderer; the lab uses a base-class smart pointer. | CORE + LAB |
| 105 | Access through pointers | `renderer_->renderMenu(...)` uses `->` to access an object through a pointer. | CORE |
| 106 | Dynamic object creation | `App` creates `ConsoleRenderer` dynamically; the OOP lab uses `std::make_unique<DemoPiece>()`. | CORE + LAB |
| 107 | Pointers to derived classes | `std::unique_ptr<DemoEntity>` owns a `DemoPiece`. | LAB |
| 108 | Base pointer to derived object | The lab invokes an overridden method through `DemoEntity` pointer ownership. | LAB |
| 109 | Polymorphism | Virtual renderer interface and `DemoEntity::description()`. | CORE + LAB |
| 110 | Compile-time and runtime polymorphism | Compile-time: overloaded constructors/functions and operators. Runtime: virtual function overrides. | CORE + LAB |
| 111 | Benefits of polymorphism | `App` can use the `Renderer` interface without depending on terminal rendering internals. | CORE |
| 112 | Early/static binding | Non-virtual method calls such as getters and free helper functions use static binding. | CORE |
| 113 | Late/dynamic binding | Virtual `render...()` and `description()` calls dispatch to the derived implementation. | CORE + LAB |
| 114 | Virtual functions | Pure virtual methods are declared in `Renderer`; `DemoEntity::description()` is virtual. | CORE + LAB |
| 115 | Rules of virtual functions | The lab uses `override` and the base uses a virtual destructor; explain matching signatures/virtual dispatch in viva. | CORE + LAB |
| 116 | Overriding with virtual functions | `ConsoleRenderer` implements renderer methods; `DemoPiece` overrides `description()`. | CORE + LAB |
| 117 | Runtime polymorphism through a base pointer | `std::unique_ptr<DemoEntity>` points to `DemoPiece` and calls `description()`. | LAB |
| 118 | Virtual destructors | `Renderer` and `DemoEntity` have virtual destructors so derived objects are safely destroyed through base pointers. | CORE + LAB |

## What not to force into the chess engine

Do **not** overload `+`, `-`, unary minus, or `++` simply to claim more topics. Do not put diamond inheritance, friend classes, or a manual `new`/`delete` exercise into the board or move-generation code. Those ideas are isolated in the small OOP Concept Lab where they can be explained without making the chess logic harder to maintain. `std::unique_ptr` is intentionally preferred to a raw pointer plus manual `delete`.

## Best viva route

1. Start the game and point to `App`, `Game`, and `Board` as real-world objects.
2. Open option **9: OOP concept lab** and demonstrate constructors, copy/assignment, `this`, friends, stream operators, inheritance, virtual inheritance, and a base pointer to a derived object.
3. In the source, show `include/Renderer.h` for the interface, `include/Board.h` for private data and public operations, and `src/Board.cpp` for out-of-class member functions using `::`.
4. Use `/perft 3` in a chess session as a software-testing feature, then demonstrate `/fen`, `/pgn`, `/save`, and `/load` for file handling and abstraction.

The purpose is not to claim all 118 topics are implemented in the chess rules. The core project remains a chess application; the OOP Concept Lab adds focused demonstrations for syllabus topics that are unrelated to chess mechanics.
