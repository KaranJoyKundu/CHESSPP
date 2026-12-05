#include "OOPConceptLab.h"
#include "Terminal.h"
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <utility>

namespace {
class MatchNote;
class LabPlayer;
void showMatchSummary(const LabPlayer& player, const MatchNote& match);

// Demonstrates constructors, constructor overloading, a default argument,
// copy construction/assignment, this-pointer chaining, and stream operators.
class LabPlayer {
    std::string name_;
    int rating_;
    static int liveObjects_;

    friend std::ostream& operator<<(std::ostream& out, const LabPlayer& player);
    friend std::istream& operator>>(std::istream& in, LabPlayer& player);
    friend void showMatchSummary(const LabPlayer& player, const MatchNote& match);
    friend class ProfileInspector;
public:
    LabPlayer() : LabPlayer("Guest", 1200) {}                         // default constructor
    explicit LabPlayer(int rating) : LabPlayer("Guest", rating) {}   // overload + explicit
    LabPlayer(std::string name, int rating = 1200)                    // parameterized + default argument
        : name_(std::move(name)), rating_(rating) { ++liveObjects_; }
    LabPlayer(const LabPlayer& other)                                 // copy constructor
        : name_(other.name_), rating_(other.rating_) { ++liveObjects_; }
    LabPlayer& operator=(const LabPlayer& other) {                    // overloaded assignment
        if (this != &other) { name_ = other.name_; rating_ = other.rating_; }
        return *this;
    }
    ~LabPlayer() { --liveObjects_; }                                  // destructor

    const std::string& name() const { return name_; }                 // inline member
    int rating() const { return rating_; }
    LabPlayer& setName(const std::string& name) { name_ = name; return *this; }
    LabPlayer& setRating(int rating) { rating_ = rating; return *this; }
    void setRating(const std::string& ratingText) {                   // function overloading
        try { rating_ = std::stoi(ratingText); } catch (...) { rating_ = 1200; }
    }
    static int liveObjects() { return liveObjects_; }                 // static member function
};
int LabPlayer::liveObjects_ = 0;

class MatchNote {
    std::string event_;
    std::string result_;
    friend void showMatchSummary(const LabPlayer& player, const MatchNote& match);
public:
    MatchNote(std::string event = "Friendly game", std::string result = "1/2-1/2")
        : event_(std::move(event)), result_(std::move(result)) {}
};

// One friend function can access private data in BOTH classes because both
// classes explicitly declare it as a friend.
void showMatchSummary(const LabPlayer& player, const MatchNote& match) {
    std::cout << "  Friend function reading two classes: " << player.name_
              << " played " << match.event_ << " (" << match.result_ << ")\n";
}

std::ostream& operator<<(std::ostream& out, const LabPlayer& player) {
    return out << player.name_ << " (rating " << player.rating_ << ')';
}
std::istream& operator>>(std::istream& in, LabPlayer& player) {
    std::string name;
    int rating = player.rating_;
    if (std::getline(in, name, '|') && in >> rating) {
        in.ignore(10000, '\n');
        player.name_ = name;
        player.rating_ = rating;
    }
    return in;
}

class ProfileInspector {
public:
    static int readPrivateRating(const LabPlayer& player) { return player.rating_; }
};

// Forward declaration + single inheritance + overriding + virtual destructor.
class DemoEntity;
class DemoPiece; // Forward declaration; definition follows the base class.
class DemoEntity {
public:
    virtual std::string description() const { return "generic entity"; }
    virtual ~DemoEntity() = default;
};
class LifetimeBase {
public:
    LifetimeBase() { std::cout << "    Base constructor\n"; }
    virtual ~LifetimeBase() { std::cout << "    Base destructor\n"; }
};
class LifetimeDerived : public LifetimeBase {
public:
    LifetimeDerived() { std::cout << "    Derived constructor\n"; }
    ~LifetimeDerived() override { std::cout << "    Derived destructor\n"; }
};

class DemoPiece : public DemoEntity {
    int privateToken_ = 42;
    friend int revealDerivedToken(const DemoPiece& piece);
public:
    std::string description() const override { return "derived chess piece"; }
};
int revealDerivedToken(const DemoPiece& piece) { return piece.privateToken_; }

// Inheritance visibility modes: the wrapper methods show that protected/private
// inherited members remain usable inside the derived class but aren't public API.
class VisibilityBase {
public:
    std::string inheritedMethod() const { return "inherited method"; }
};
class PublicMode : public VisibilityBase {};
class ProtectedMode : protected VisibilityBase {
public:
    std::string useInternally() const { return inheritedMethod(); }
};
class PrivateMode : private VisibilityBase {
public:
    std::string useInternally() const { return inheritedMethod(); }
};

// Multiple, multilevel, hierarchical, hybrid and virtual inheritance example.
// Virtual Person inheritance solves the duplicate-name diamond.
class Person {
protected:
    std::string name_;
public:
    explicit Person(std::string name) : name_(std::move(name)) {}
    virtual ~Person() = default;
};
class RatedPlayer : virtual public Person {
protected:
    int rating_;
public:
    RatedPlayer(std::string name, int rating) : Person(name), rating_(rating) {}
    static std::string classLabel() { return "rated tournament player"; }
};
class ClubMember : virtual public Person {
protected:
    std::string club_;
public:
    ClubMember(std::string name, std::string club) : Person(name), club_(std::move(club)) {}
};
class TournamentPlayer : public RatedPlayer, public ClubMember {
public:
    TournamentPlayer(std::string name, int rating, std::string club)
        : Person(name), RatedPlayer(name, rating), ClubMember(name, std::move(club)) {}
    std::string summary() const {
        return name_ + " | rating " + std::to_string(rating_) + " | club " + club_;
    }
};

LabPlayer makePracticePlayer() { return LabPlayer("Returned object", 1450); }
void showPlayer(const LabPlayer& player) { std::cout << "  Object passed by const reference: " << player << '\n'; }
std::string ratingLabel(int rating) { return rating >= 1800 ? "advanced" : "developing"; }
std::string ratingLabel(const LabPlayer& player) { return ratingLabel(player.rating()); }
} // namespace

void OOPConceptLab::run() {
    Terminal::clear();
    std::cout << "\033[1;38;2;115;190;245m  CHESS++ | OOP CONCEPT LAB\033[0m\n\n";
    std::cout << "This is a compact executable viva aid. The chess engine remains the real project;\n"
                 "this page demonstrates syllabus concepts that would be awkward to force into chess rules.\n\n";

    LabPlayer defaultPlayer;
    LabPlayer namedPlayer("Demo Player", 1650);               // parameterized constructor
    LabPlayer ratingOnly(1400);                         // overloaded constructor
    LabPlayer copiedPlayer(namedPlayer);                // copy constructor
    LabPlayer assignedPlayer;
    assignedPlayer = ratingOnly;                        // copy assignment
    namedPlayer.setName("Demo Player").setRating(1700);       // this pointer + cascading calls
    assignedPlayer.setRating("1520");                  // overloaded member function

    std::cout << "[CLASSES / OBJECTS / CONSTRUCTORS]\n";
    std::cout << "  Default: " << defaultPlayer << "\n  Parameterized + default argument: " << copiedPlayer
              << "\n  Overloaded constructor: " << ratingOnly << "\n  Copy assignment: " << assignedPlayer << '\n';
    showPlayer(namedPlayer);                            // object as function argument
    LabPlayer returned = makePracticePlayer();          // returning an object
    std::cout << "  Returned object: " << returned << '\n';
    LabPlayer players[3] = {defaultPlayer, namedPlayer, returned}; // array of objects
    std::cout << "  Array of objects [1]: " << players[1] << '\n';
    std::cout << "  Function overloading: ratingLabel(1700)=" << ratingLabel(1700)
              << ", ratingLabel(player)=" << ratingLabel(namedPlayer) << '\n';
    std::cout << "  Static live-object count: " << LabPlayer::liveObjects() << '\n';

    std::cout << "\n[FRIEND FUNCTIONS / STREAM OPERATOR OVERLOADING]\n";
    MatchNote note("KUET practice match", "1-0");
    showMatchSummary(namedPlayer, note);
    std::cout << "  Friend class reads private rating: " << ProfileInspector::readPrivateRating(namedPlayer) << '\n';
    std::istringstream input("Demo Player|1337\n");
    LabPlayer streamed;
    input >> streamed;                                  // overloaded input operator >>
    std::cout << "  Overloaded output operator <<: " << streamed << '\n';

    std::cout << "\n[INHERITANCE / POINTERS / RUNTIME POLYMORPHISM]\n";
    std::unique_ptr<DemoEntity> basePointer = std::make_unique<DemoPiece>();
    std::cout << "  Base pointer to derived object calls virtual method: " << basePointer->description() << '\n';
    std::cout << "  Friend function declared by derived class reads its private token: " << revealDerivedToken(static_cast<const DemoPiece&>(*basePointer)) << '\n';
    PublicMode publicMode; ProtectedMode protectedMode; PrivateMode privateMode;
    std::cout << "  Public inheritance exposes inheritedMethod(): " << publicMode.inheritedMethod() << '\n';
    std::cout << "  Protected/private inheritance restricts it; wrappers still work: "
              << protectedMode.useInternally() << ", " << privateMode.useInternally() << '\n';
    TournamentPlayer tournament("Ada", 1820, "KUET Chess Club");
    std::cout << "  Hybrid + multiple inheritance with virtual base: " << tournament.summary() << '\n';
    std::cout << "  Inherited static member: " << TournamentPlayer::classLabel() << '\n';
    std::cout << "  Virtual Person base avoids two separate Person subobjects in the diamond.\n";
    std::cout << "  Constructor/destructor order (base then derived; destruction reverses):\n";
    { LifetimeDerived lifetimeExample; }

    std::cout << "\n[CONNECTION TO THE REAL CHESS PROJECT]\n";
    std::cout << "  ChessPiece: constructors, private attributes, getters, == operator.\n"
                 "  Board: owns 64 ChessPiece objects and protects board state.\n"
                 "  Renderer -> ConsoleRenderer: inheritance, overriding, virtual destructor.\n"
                 "  App: composes Game, Scoreboard and a dynamically managed Renderer.\n"
                 "  SaveManager / PgnImporter: file handling and abstraction.\n\n";
    std::cout << "Note: the demo uses std::unique_ptr for automatic cleanup instead of manual delete.\n";
    Terminal::pause("\n  Press Enter to return to the main menu...");
}
