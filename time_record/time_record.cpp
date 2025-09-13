#include <iostream>
#include <fstream>
#include <vector>
#include <time.h>
 
using namespace std;

//RFC2616... txt 파일을 읽어오기 위한 함수
string importTxt(){
    // ifstream 객체를 생성하고 open메소드를 통해 txt파일을 읽어옵니다.
    ifstream in;
    in.open("RFC2616_modified.txt");
    
    //파일을 열 수 없다면 에러를 출력하고 함수를 종료합니다.
    if(!in){
        cout << "파일을 열 수 없습니다." << endl;
        return " ";
    }

    //파일에서 데이터를 읽어와서 문자열 변수에 저장합니다.
    string s((istreambuf_iterator<char>(in)),istreambuf_iterator<char>());

    in.close(); // 파일을 닫아줍니다.
    // cout << s << endl;

    return s; // 파일의 내용을 담은 문자열을 반환합니다.
}

vector<int> kmp_nt; // kmp알고리즘 next테이블
string p; // 사용자가 검색을 원하는 패턴 값 저장

// kmp next 배열 생성을 위한 함수
void initNext(const string& p) {
    int M = p.size(); // 패턴 p의 길이
    
    // 초기화할 인덱스 i와 접두사 접미사 일치 테이블의 인덱스 j를 선언 및 초기화
    int i = 0, j = 0;
    
    // 패턴의 첫 번째 문자에 대한 테이블 값은 -1로 설정
    // (문자 하나에 접두사 접미사 일치를 따질 수 없음)
    for (i = 0, j = -1; i < M; i++, j++) {
        // 테이블 값인 j를 kmp_nt 벡터에 추가
        kmp_nt.push_back(j);
        
        // 현재 위치에서 p[i]와 p[j]가 다르다면
        // j를 kmp_nt[j]와 바꿔 이전 인덱스로 이동 -> 다시 비교하면서 접두사 접미사 일치 탐색
        while ((j >= 0) && (p[i] != p[j])) j = kmp_nt[j];
    }
}

// next 테이블을 활용하여 문자열 매칭
vector<int> kmp(const string& p, const string& t) {
    //패턴과 텍스트의 길이를 저장
    int M = p.size(); // 패턴의 길이
    int N = t.size(); // 텍스트의 길이

    //패턴 p에 대한, kmp알고리즘의 next 테이블 초기화
    initNext(p);

    // 매치된 인덱스를 저장할 벡터 초기화
    vector<int> match_indices;

    // i는 텍스트의 인덱스, j는 패턴의 인덱스
    int i = 0, j = 0;

    // 텍스트를 끝까지 순회하면서 패턴 매칭을 수행
    for (i = 0, j = 0; j < M && i < N; i++, j++) {
        // 패턴과 텍스트의 문자가 일치하지 않는 경우
        // kmp_next 테이블을 이용하여 j를 업데이트한다
        while ((j >= 0) && (t[i] != p[j])) j = kmp_nt[j];

        // 패틴이 매치된 경우
        if (j == M - 1) {
            // 매치된 인덱스를 벡터에 추가한다
            match_indices.push_back(i - M + 1);
            // next 테이블을 이용하여 j를 업데이트(추가로 매치되는 요소를 찾을 수 있도록)
            j = kmp_nt[j];
        }
    }
    //매치된 인덱스를 담은 벡터 반환
    return match_indices;
}


const int NUM = 256; //보이어무어 알고리즘에 사용할 ASCII 문자수
int skip[NUM];

void initSkip(const string& p) {
    int i, M = p.size();
    for (i = 0; i < NUM; i++) skip[i] = M; // skip 배열의 모든 요소를 패턴 길이로 초기화
    for (i = 0; i < M; i++) skip[p[i]] = M - i - 1; // 패턴의 각 문자에 대해 skip 배열 수정
}

vector<int> bm_algorithm(const string& p, const string& t) {
    int M = p.size(); // 패턴 p의 길이
    int N = t.size(); // 텍스트 t의 길이
    initSkip(p); // skip 배열 초기화
    vector<int> match_indices; // 패턴이 일치하는 위치의 인덱스를 저장할 벡터
    int i = M - 1, j = M - 1; // 패턴을 텍스트와 비교할 인덱스 초기화
    
    // 텍스트를 끝까지 탐색할 때까지 반복
    while (i < N) {
        // 현재 텍스트와 패턴의 문자가 일치하는지 확인
        if (t[i] == p[j]) {
            // j가 0이면, 패턴의 첫 문자부터 끝까지 일치 -> 결과 벡터에 인덱스를 추가하고 다음 패턴 위치로
            if (j == 0) {
                match_indices.push_back(i); // 일치하는 위치의 인덱스 저장
                i += M; // 패턴의 길이만큼 건너뜀
                j = M - 1; // j를 다시 패턴의 마지막 인덱스로 초기화
            } else {
                i--; // 텍스트 인덱스를 하나 왼쪽으로 이동
                j--; // 패턴 인덱스를 하나 왼쪽으로 이동
            }
        } else {
            // 현재 텍스트와 패턴의 문자가 일치하지 않는 경우
            i += max(1, M - j); // 보이어-무어 스킵 이용하여 이동
            j = M - 1; // j를 다시 패턴의 마지막 인덱스로 초기화
        }
    }
    return match_indices; // 패턴이 일치하는 위치의 인덱스를 반환
}

const int d = 256; // 문자 집합 크기
const int q = 101; // 해시 함수의 모듈러 값

vector<int> rk_algorithm(const string& p, const string& t) {
    vector<int> match_indices; // 일치하는 위치들을 저장하는 벡터
    int m = p.size(); // 패턴의 길이
    int n = t.size(); // 텍스트의 길이

    int dmod = 1; // d^m mod q를 저장하는 변수
    int h1 = 0; // 패턴의 해시값
    int h2 = 0; // 텍스트의 해시값

    // d^m mod q 계산
    for (int i = 0; i < m - 1; ++i)
        dmod = (d * dmod) % q;

    // 초기 패턴과 텍스트의 해시값 계산
    for (int i = 0; i < m; ++i) {
        h1 = (d * h1 + p[i]) % q; // 패턴의 해시값
        h2 = (d * h2 + t[i]) % q; // 텍스트의 해시값
    }

    // 라빈-카프 알고리즘 수행
    for (int i = 0; i <= n - m; ++i) {
        if (h1 == h2) { // 해시값이 일치하는 경우 실제 문자열 비교
            bool match = true;
            for (int j = 0; j < m; ++j) {
                if (p[j] != t[i + j]) {
                    match = false;
                    break;
                }
            }
            if (match) match_indices.push_back(i); // 일치하는 위치 저장
        }
        // 다음 해시값 계산
        if (i < n - m) {
            h2 = (d * (h2 - t[i] * dmod) + t[i + m]) % q;
            if (h2 < 0) // 음수면 모듈러 연산 적용
                h2 += q;
        }
    }
    return match_indices; // 모든 일치하는 위치들을 반환
}



int main(void){
    // string txtDocument = importTxt(); //예제 txt파일 읽어옴
    string txtDocument = "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa";
    cout << "텍스트 내용은 다음과 같습니다 : " << txtDocument << endl;
    cout << "검색하려는 패턴을 입력하십시오:";
    getline(cin, p); // 사용자에게 패턴을 입력받을 때, 공백을 포함해서 받기 위해 getline()사용     
    
    clock_t start, end;
    double result;
    
   
    // //KMP 알고리즘 실행 결과 확인
    // start = clock(); //시간 측정 시작
    // vector<int> kmp_result = kmp(p,txtDocument);
    // if(!kmp_result.empty()){
    //     cout << "KMP 탐색 결과는 다음과 같습니다" << endl;
    //     cout << "개수: " << kmp_result.size() << endl;
    //     cout << "위치: ";
    //     for (int idx : kmp_result) {
    //         cout << idx << " ";
    //     }
    //     cout << endl;
    // } else { 
    //     cout << "입력하신 값은 'RFC2616_modified.txt'에서 찾을 수 없습니다." << endl; 
    // }
    // end = clock(); //시간 측정 끝
    // result = (double)(end - start);
    // cout << "측정된 시간:" << result << endl;

   
    // //보이어 무어 알고리즘 실행 결과 확인
    // start = clock(); //시간 측정 시작
    // vector<int> bm_result = bm_algorithm(p, txtDocument);
    //  if(!bm_result.empty()){
    //     cout << "보이어-무어 탐색 결과는 다음과 같습니다" << endl;
    //     cout << "개수: " << bm_result.size() << endl;
    //     cout << "위치: ";
    //     for (int idx : bm_result) {
    //         cout << idx << " ";
    //     }
    //     cout << endl;
    // } else { 
    //     cout << "입력하신 값은 'RFC2616_modified.txt'에서 찾을 수 없습니다." << endl; 
    // }
    // end = clock(); //시간 측정 끝
    // result = (double)(end - start);
    // cout << "측정된 시간:" << result << endl;
    //라빈-카프 알고리즘 실행 결과 확인
    start = clock(); //시간 측정 시작
    vector<int> rk_result = rk_algorithm(p, txtDocument);
     if(!rk_result.empty()){
        cout << "라빈-카프 탐색 결과는 다음과 같습니다" << endl;
        cout << "개수: " << rk_result.size() << endl;
        cout << "위치: ";
        for (int idx : rk_result) {
            cout << idx << " ";
        }
        cout << endl;
    } else { 
        cout << "입력하신 값은 'RFC2616_modified.txt'에서 찾을 수 없습니다." << endl; 
    }
    end = clock(); //시간 측정 끝
    result = (double)(end - start);
    cout << "측정된 시간:" << result << endl;
}