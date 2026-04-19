#include <iostream>
#include <string>
#include <cstring>
#include <windows.h>
using namespace std;

// Utility to set console text color
void setColor(WORD color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

// Forward declarations
class Page;
class Post;
class Comment;
class Activity;
class Date;
class User;

// Date class
class Date {
public:
    int day, month, year;
    static Date currentDate;

    Date(int d = 1, int m = 1, int y = 2023) : day(d), month(m), year(y) {}
    void setCurrentDate(int d, int m, int y) { day = d; month = m; year = y; }
    void display() const {
        setColor(11); // Light aqua
        cout << day << "/" << month << "/" << year;
        setColor(7); // Reset to default
    }
    bool isEqual(const Date& other) const { return day == other.day && month == other.month && year == other.year; }
    bool isWithin24Hours(const Date& other) const {
        if (year != other.year || month != other.month) return false;
        return (day == other.day) || (other.day - day == 1);
    }
};
Date Date::currentDate;

// Activity class
class Activity {
public:
    int type;
    char* value;
    Activity(int t = 0, const char* v = "") : type(t) {
        value = new char[strlen(v) + 1];
        strcpy_s(value, strlen(v) + 1, v);
    }
    Activity(const Activity& other) : type(other.type) {
        value = new char[strlen(other.value) + 1];
        strcpy_s(value, strlen(other.value) + 1, other.value);
    }
    Activity& operator=(const Activity& other) {
        if (this != &other) {
            delete[] value;
            type = other.type;
            value = new char[strlen(other.value) + 1];
            strcpy_s(value, strlen(other.value) + 1, other.value);
        }
        return *this;
    }
    ~Activity() { delete[] value; }
    const char* description() const {
        switch (type) {
        case 1: return "feeling";
        case 2: return "thinking about";
        case 3: return "making";
        case 4: return "celebrating";
        default: return "";
        }
    }
};

// Comment class
class Comment {
public:
    char* content;
    Date commentDate;

    Comment(const char* text = "", const Date& d = Date()) : commentDate(d) {
        content = new char[strlen(text) + 1];
        strcpy_s(content, strlen(text) + 1, text);
    }
    Comment(const Comment& other) : commentDate(other.commentDate) {
        content = new char[strlen(other.content) + 1];
        strcpy_s(content, strlen(other.content) + 1, other.content);
    }
    Comment& operator=(const Comment& other) {
        if (this != &other) {
            delete[] content;
            commentDate = other.commentDate;
            content = new char[strlen(other.content) + 1];
            strcpy_s(content, strlen(other.content) + 1, other.content);
        }
        return *this;
    }
    ~Comment() { delete[] content; }
    void display() const {
        setColor(10); // Light green for comments
        cout << "Comment (";
        commentDate.display();
        cout << "): " << content << endl;
        setColor(7);
    }
};

// Post class
class Post {
public:
    int postID;
    char* author;
    char* content;
    Date postDate;
    Activity activityType;
    Comment** comments;
    int numComments;
    int maxComments;

    Post(int id, const char* auth, const char* txt, const Date& date, const Activity& act)
        : postID(id), postDate(date), activityType(act) {
        author = new char[strlen(auth) + 1];
        strcpy_s(author, strlen(auth) + 1, auth);
        content = new char[strlen(txt) + 1];
        strcpy_s(content, strlen(txt) + 1, txt);

        maxComments = 10;
        numComments = 0;
        comments = new Comment * [maxComments];
        for (int i = 0; i < maxComments; ++i) comments[i] = nullptr;
    }
    ~Post() {
        delete[] author;
        delete[] content;
        for (int i = 0; i < numComments; ++i) delete comments[i];
        delete[] comments;
    }
    void addComment(const Comment& c) {
        if (numComments < maxComments) comments[numComments++] = new Comment(c);
    }
    void display() const {
        setColor(9); // Light blue for posts
        cout << "Post ID: " << postID << endl;
        setColor(13); // Light purple for author
        cout << "Author: " << author << endl;
        setColor(11);
        cout << "Date: "; postDate.display(); cout << endl;
        setColor(14); // Light yellow for activity
        cout << "Activity: " << activityType.description() << " " << activityType.value << endl;
        setColor(7);
        cout << "Content: " << content << endl;
        cout << "-- Comments --" << endl;
        for (int i = 0; i < numComments; ++i) comments[i]->display();
        cout << "------------------------" << endl;
        setColor(7);
    }
};

// Page class
class Page {
public:
    char* pageID;
    char* title;
    Post** timeline;
    int numPosts;
    int maxPosts;
    int likes;

    Page(const char* id = "", const char* t = "") : numPosts(0), likes(0) {
        pageID = new char[strlen(id) + 1]; strcpy_s(pageID, strlen(id) + 1, id);
        title = new char[strlen(t) + 1]; strcpy_s(title, strlen(t) + 1, t);
        maxPosts = 10;
        timeline = new Post * [maxPosts];
        for (int i = 0; i < maxPosts; ++i) timeline[i] = nullptr;
    }
    ~Page() {
        for (int i = 0; i < numPosts; ++i) delete timeline[i];
        delete[] timeline;
        delete[] pageID;
        delete[] title;
    }
    void addPost(Post* p) { if (numPosts < maxPosts) timeline[numPosts++] = p; }
    void addLike() { likes++; }
    void display() const {
        setColor(12); // Light red for page title
        cout << "Page: " << title << " (" << pageID << ")" << endl;
        setColor(14);
        cout << "Likes: " << likes << endl;
        setColor(7);
        cout << "Timeline:" << endl;
        for (int i = 0; i < numPosts; ++i) timeline[i]->display();
        setColor(7);
    }
};

// User class
class User {
public:
    char* userID;
    char* name;
    User** friends;
    Page** likedPages;
    Post** posts;
    int numFriends, numPages, numPosts;
    int maxFriends, maxPages, maxPosts;

    User(const char* id, const char* n) : numFriends(0), numPages(0), numPosts(0), maxFriends(10), maxPages(10), maxPosts(10) {
        userID = new char[strlen(id) + 1]; strcpy_s(userID, strlen(id) + 1, id);
        name = new char[strlen(n) + 1];  strcpy_s(name, strlen(n) + 1, n);
        friends = new User * [maxFriends];
        likedPages = new Page * [maxPages];
        posts = new Post * [maxPosts];
        for (int i = 0; i < maxFriends; ++i) friends[i] = nullptr;
        for (int i = 0; i < maxPages; ++i) likedPages[i] = nullptr;
        for (int i = 0; i < maxPosts; ++i) posts[i] = nullptr;
    }
    ~User() {
        delete[] userID;
        delete[] name;
        delete[] friends;
        delete[] likedPages;
        for (int i = 0; i < numPosts; ++i) delete posts[i];
        delete[] posts;
    }
    void addFriend(User* u) { if (numFriends < maxFriends) friends[numFriends++] = u; }
    void viewFriendList() const {
        setColor(10);
        cout << name << "'s friends:" << endl;
        for (int i = 0; i < numFriends; ++i) setColor(7), cout << "- " << friends[i]->name << endl;
        setColor(7);
    }
    void likePage(Page* p) { if (numPages < maxPages) likedPages[numPages++] = p; }
    void addPost(Post* p) { if (numPosts < maxPosts) posts[numPosts++] = p; }
    void viewPosts() const {
        setColor(9);
        cout << name << "'s posts:" << endl;
        for (int i = 0; i < numPosts; ++i) posts[i]->display();
        setColor(7);
    }
};

// SocialNetworkApp class
class SocialNetworkApp {
public:
    User** users;
    Page** pages;
    Post** posts;
    int userCount, pageCount, postCount;
    int maxUsers, maxPages, maxPosts;

    SocialNetworkApp(int mu = 10, int mp = 10, int mpo = 20)
        : userCount(0), pageCount(0), postCount(0), maxUsers(mu), maxPages(mp), maxPosts(mpo) {
        users = new User * [maxUsers];
        pages = new Page * [maxPages];
        posts = new Post * [maxPosts];
        for (int i = 0; i < maxUsers; ++i) users[i] = nullptr;
        for (int i = 0; i < maxPages; ++i) pages[i] = nullptr;
        for (int i = 0; i < maxPosts; ++i) posts[i] = nullptr;
    }
    ~SocialNetworkApp() {
        for (int i = 0; i < userCount; ++i) delete users[i]; delete[] users;
        for (int i = 0; i < pageCount; ++i) delete pages[i]; delete[] pages;
        for (int i = 0; i < postCount; ++i) delete posts[i]; delete[] posts;
    }
    void addUser(User* u) { if (userCount < maxUsers) users[userCount++] = u; }
    void addPage(Page* p) { if (pageCount < maxPages) pages[pageCount++] = p; }
    void addPost(Post* p) { if (postCount < maxPosts) posts[postCount++] = p; }
    void viewAllUsers() const {
        setColor(14); cout << "All Users:" << endl;
        for (int i = 0; i < userCount; ++i) setColor(7), cout << "- " << users[i]->name << " (" << users[i]->userID << ")" << endl;
        setColor(7);
    }
    void viewAllPages() const {
        setColor(14); cout << "All Pages:" << endl;
        for (int i = 0; i < pageCount; ++i) setColor(7), cout << "- " << pages[i]->pageID << endl;
        setColor(7);
    }
    void viewTimeline(const char* userId) const {
        for (int i = 0; i < userCount; ++i) {
            if (strcmp(users[i]->userID, userId) == 0) { users[i]->viewPosts(); return; }
        }
        setColor(4); cout << "User not found." << endl; setColor(7);
    }
};

int main() {
    SocialNetworkApp app;
    // Create users
    User* alice = new User("u1", "Alice");
    User* bob = new User("u2", "Bob");
    alice->addFriend(bob);
    // Create page
    Page* p1 = new Page("p1", "FunPage");
    alice->likePage(p1);
    // Create post
    Post* post1 = new Post(1, "Alice", "Hello, world!", Date(5, 12, 2025), Activity(1, "excited"));
    post1->addComment(Comment("Nice post!", Date(5, 12, 2025)));
    alice->addPost(post1);
    // Register in app
    app.addUser(alice); app.addUser(bob);
    app.addPage(p1);
    app.addPost(post1);
    // Display
    app.viewAllUsers();
    app.viewAllPages();
    cout << endl;
    setColor(13); cout << "Alice's timeline:" << endl; setColor(7);
    app.viewTimeline("u1");
    return 0;
}
