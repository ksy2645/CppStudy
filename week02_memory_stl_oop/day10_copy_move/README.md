# Day 10 - Copy and Move Concept

## 목표
복사와 이동의 개념을 이해하고, 자원 소유 객체의 복사가 왜 위험할 수 있는지 체감한다.

## 구현 내용
- IntBuffer 클래스
- 동적 배열 생성/해제
- 값 채우기
- 출력
- 값 전달 실험
- std::vector<T> 처럼 안전한 컨테이너 사용
- deepcopy 직접 구현
- delete 키워드 사용하여 대입 연산자 비활성하기

## 핵심 포인트
- 자원 소유 객체의 복사는 신중해야 한다.
- 얕은 복사는 double delete 같은 문제를 만들 수 있다.
- const reference는 복사 비용을 줄이는 데 도움이 된다.