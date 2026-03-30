# Day 01 - Value / Reference / Const

## 목표
값 전달, 참조 전달, const 참조의 차이를 이해한다.

## 구현 내용
- playerStats 구조체 작성
- healByValue
- healByReference
- printStatsReadonly
- takeDamage
- isDead

## 배운 점
- 값 전달은 복사다
- 참조 전달은 원본 수정이다
- const 참조는 읽기 전용 + 복사 비용 감소에 유리하다

## 실행 결과 요약
참조 인자 (&)는 함수 내부에서 변경 시, 참조된 객체에 영향을 준다.