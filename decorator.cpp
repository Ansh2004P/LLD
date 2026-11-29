#include <bits.stdc++.h>
using namespace std;

class TextView {
    public:
        virtual void render() =0;
        virtual ~TextView() =default;
};

// one subclass per feature...
// class PlainTextView : public TextView {
//     private:
//         string text;
//     public:
//         PlainTextView(string text) : text(text) {}

//         void render() override {
//             cout <<text;
//         }
// };

// class BoldTextView : public TextView {
//     private:
//         string text;
//     public:
//         BoldTextView(string text) : text(text) {}

//         void render() override {
//             cout<< "<b>" <<text <<"</b>";
//         }
// };

// // One subclass per combination...
// class BoldItalicTextView : public TextView {
// private:
//     string text;

// public:
//     BoldItalicTextView(string text) : text(move(text)) {}

//     void render() override {
//         cout << "<i><b>" << text << "</b></i>";
//     }
// };

// BoldUnderlineTextView, ItalicUnderlineTextView,
// BoldItalicUnderlineTextView... it keeps going.



// With Decorator 

// Concrete Component
class PlainTextView : public TextView {
private:
   string text;

public:
   PlainTextView(string text) : text(text) {}

   void render() override {
       cout << text;
   }
};

// Abstract Decorator
class TextDecorator : public TextView {
    protected:
        TextView* inner;
    public:
        TextDecorator(TextView* inner) : inner(inner) {}
};

// Concrete decorator
class BoldDecorator : public TextDecorator {
    public:
        BoldDecorator(TextView* inner) : TextDecorator(inner) {}

        void render() override {
            cout<< "<b>";
            inner->render();
            cout<<"</b>";
        }
};

class ItalicDecorator : public TextDecorator {
public:
   ItalicDecorator(TextView* inner) : TextDecorator(inner) {}

   void render() override {
       cout << "<i>";
       inner->render();
       cout << "</i>";
   }
};

class UnderlineDecorator : public TextDecorator {
public:
   UnderlineDecorator(TextView* inner) : TextDecorator(inner) {}

   void render() override {
       cout << "<u>";
       inner->render();
       cout << "</u>";
   }
};

int main() {
    PlainTextView text("Hello, world!");

    cout<<"Plain:          ";
    text.render();
    cout<<endl;

    // Single decorator: Bold
    cout << "Bold:                    ";
    BoldDecorator boldText(&text);
    boldText.render();
    cout << endl;

    // Two Decorators: Italic + underline
    cout<< "Italic + Underline: ";
    ItalicDecorator italic(&text);
    UnderlineDecorator italicUnderline(&italic);
    italicUnderline.render();
    cout<<end;

    // Three decorators: Bold + Italic + Underline
    cout << "Bold + Italic + Underline: ";
    BoldDecorator bold(&text);
    ItalicDecorator italicBold(&bold);
    UnderlineDecorator allStyles(&italicBold);
    allStyles.render();
    cout << endl;
    return 0;
}