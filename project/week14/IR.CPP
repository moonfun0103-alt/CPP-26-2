#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cmath>
#include <cctype>
#include <stdexcept>
using namespace std;

// 문자열 전체 소문자화 함수 (조건 2)
string toLowerString(string text) {
    for (char& c : text) {
        c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
    }
    return text;
}

// 전처리 옵션(useLowercase)을 반영한 토큰화 함수
vector<string> tokenize(string text, bool useLowercase) {
    if (useLowercase) {
        text = toLowerString(text);
    }

    vector<string> words;
    string word = "";

    for (char c : text) {
        if (c == ' ' || c == '\n' || c == '\t') {
            if (word != "") {
                words.push_back(word);
                word = "";
            }
        }
        else {
            word += c;
        }
    }

    if (word != "")
        words.push_back(word);

    return words;
}

class Document {
public:
    string filename;
    vector<string> words;
    vector<double> vec; // 선택된 표현 방식의 벡터 저장
    double similarity;

    Document(string filename) {
        this->filename = filename;
        similarity = 0.0;
    }

    void load(bool useLowercase) {
        ifstream file(filename);

        if (!file)
            throw runtime_error("파일을 열 수 없습니다: " + filename);

        string text = "";
        string line;

        while (getline(file, line))
            text += line + " ";

        words = tokenize(text, useLowercase);
        file.close();
    }
};

int findWord(const vector<string>& vocabulary, string word) {
    for (int i = 0; i < vocabulary.size(); i++) {
        if (vocabulary[i] == word)
            return i;
    }
    return -1;
}

vector<string> buildVocabulary(const vector<Document>& documents) {
    vector<string> vocabulary;

    for (const Document& doc : documents) {
        for (string word : doc.words) {
            if (findWord(vocabulary, word) == -1)
                vocabulary.push_back(word);
        }
    }

    return vocabulary;
}

// 1. Simple Term Frequency Vector (Count-vector)
vector<double> makeTFVector(const vector<string>& words, const vector<string>& vocabulary) {
    vector<double> tf(vocabulary.size(), 0.0);

    for (string word : words) {
        int index = findWord(vocabulary, word);
        if (index != -1)
            tf[index]++;
    }
    return tf;
}

// 2. Binary Vector (있으면 1, 없으면 0)
vector<double> makeBinaryVector(const vector<string>& words, const vector<string>& vocabulary) {
    vector<double> bin(vocabulary.size(), 0.0);

    for (string word : words) {
        int index = findWord(vocabulary, word);
        if (index != -1)
            bin[index] = 1.0;
    }
    return bin;
}

// 3. Smoothing TF Vector: log(1 + tf)
vector<double> makeSmoothingTFVector(const vector<string>& words, const vector<string>& vocabulary) {
    vector<double> tf = makeTFVector(words, vocabulary);

    for (int i = 0; i < tf.size(); i++) {
        if (tf[i] > 0)
            tf[i] = log(1.0 + tf[i]);
    }
    return tf;
}

// IDF 벡터 계산: log((N + 1) / (df + 1)) + 1 (스무딩 IDF 적용으로 0 나눗셈 및 가중치 0 방지)
vector<double> computeIDF(const vector<Document>& documents, const vector<string>& vocabulary) {
    int N = documents.size();
    vector<double> idf(vocabulary.size(), 0.0);

    for (int i = 0; i < vocabulary.size(); i++) {
        int df = 0;
        for (const Document& doc : documents) {
            if (findWord(doc.words, vocabulary[i]) != -1) {
                df++;
            }
        }
        idf[i] = log(static_cast<double>(N + 1) / (df + 1)) + 1.0;
    }
    return idf;
}

// 4. TF-IDF Vector: TF * IDF
vector<double> makeTFIDFVector(const vector<string>& words, const vector<string>& vocabulary, const vector<double>& idf) {
    vector<double> tf = makeTFVector(words, vocabulary);
    vector<double> tfidf(vocabulary.size(), 0.0);

    for (int i = 0; i < vocabulary.size(); i++) {
        tfidf[i] = tf[i] * idf[i];
    }
    return tfidf;
}

double cosineSimilarity(const vector<double>& a, const vector<double>& b) {
    double dot = 0.0;
    double normA = 0.0;
    double normB = 0.0;

    for (int i = 0; i < a.size(); i++) {
        dot += a[i] * b[i];
        normA += a[i] * a[i];
        normB += b[i] * b[i];
    }

    if (normA == 0 || normB == 0)
        return 0.0;

    return dot / (sqrt(normA) * sqrt(normB));
}

void printVector(const vector<double>& v) {
    cout << "[ ";

    for (double value : v)
        cout << value << " ";

    cout << "]" << endl;
}

int main() {
    try {
        // [조건 2] 사용자에게 전처리 방식 묻기
        int preprocessChoice;
        cout << "전처리 방식을 선택하세요 (1: 원본 유지, 2: 전체 소문자화): ";
        cin >> preprocessChoice;
        if (preprocessChoice != 1 && preprocessChoice != 2) {
            throw invalid_argument("잘못된 전처리 방식 선택입니다.");
        }
        bool useLowercase = (preprocessChoice == 2);

        // [조건 1] 사용자에게 Vector 표현 방식 묻기
        int vectorChoice;
        cout << "Vector 표현 방식을 선택하세요" << endl;
        cout << "1. Simple TF (Count-vector)" << endl;
        cout << "2. Binary Vector (0 or 1)" << endl;
        cout << "3. Smoothing TF Vector" << endl;
        cout << "4. TF-IDF Vector" << endl;
        cout << "선택: ";
        cin >> vectorChoice;
        if (vectorChoice < 1 || vectorChoice > 4) {
            throw invalid_argument("잘못된 Vector 표현 방식 선택입니다.");
        }
        cin.ignore(); // 이후 getline(cin, query)를 위해 입력 버퍼의 개행문자('\n') 제거

        vector<Document> documents;
        documents.push_back(Document("doc1.txt"));
        documents.push_back(Document("doc2.txt"));
        documents.push_back(Document("doc3.txt"));
        documents.push_back(Document("doc4.txt"));

        for (Document& doc : documents)
            doc.load(useLowercase);

        vector<string> vocabulary = buildVocabulary(documents);

        cout << endl << "Vocabulary" << endl;
        cout << "[ ";
        for (string word : vocabulary)
            cout << word << " ";
        cout << "]" << endl;

        // TF-IDF 선택 시 미리 문서 집합 기반 IDF 계산
        vector<double> idf;
        if (vectorChoice == 4) {
            idf = computeIDF(documents, vocabulary);
        }

        // 선택된 표현 방식에 따라 문서 벡터 생성
        string vectorTypeName;
        for (Document& doc : documents) {
            if (vectorChoice == 1) {
                doc.vec = makeTFVector(doc.words, vocabulary);
                vectorTypeName = "Simple TF";
            }
            else if (vectorChoice == 2) {
                doc.vec = makeBinaryVector(doc.words, vocabulary);
                vectorTypeName = "Binary";
            }
            else if (vectorChoice == 3) {
                doc.vec = makeSmoothingTFVector(doc.words, vocabulary);
                vectorTypeName = "Smoothing TF";
            }
            else if (vectorChoice == 4) {
                doc.vec = makeTFIDFVector(doc.words, vocabulary, idf);
                vectorTypeName = "TF-IDF";
            }
        }

        cout << endl;
        cout << "Document " << vectorTypeName << " Vectors" << endl;
        for (Document& doc : documents) {
            cout << doc.filename << " ";
            printVector(doc.vec);
        }

        cout << endl;
        cout << "검색어를 입력하세요: ";

        string query;
        getline(cin, query);

        // 쿼리에도 동일한 전처리 및 벡터 표현 방식 적용
        vector<string> queryWords = tokenize(query, useLowercase);
        vector<double> queryVector;

        if (vectorChoice == 1)
            queryVector = makeTFVector(queryWords, vocabulary);
        else if (vectorChoice == 2)
            queryVector = makeBinaryVector(queryWords, vocabulary);
        else if (vectorChoice == 3)
            queryVector = makeSmoothingTFVector(queryWords, vocabulary);
        else if (vectorChoice == 4)
            queryVector = makeTFIDFVector(queryWords, vocabulary, idf);

        cout << "Query " << vectorTypeName << " Vector ";
        printVector(queryVector);

        cout << endl;
        cout << "Search Result" << endl;

        for (Document& doc : documents) {
            doc.similarity = cosineSimilarity(queryVector, doc.vec);
            cout << doc.filename << " : " << doc.similarity << endl;
        }

        int bestIndex = 0;
        for (int i = 1; i < documents.size(); i++) {
            if (documents[i].similarity > documents[bestIndex].similarity)
                bestIndex = i;
        }

        cout << endl;
        cout << "가장 유사한 문서: " << documents[bestIndex].filename << endl;
        cout << "유사도: " << documents[bestIndex].similarity << endl;
    }
    catch (const exception& e) {
        cerr << "오류: " << e.what() << endl;
        return 1;
    }

    return 0;
}