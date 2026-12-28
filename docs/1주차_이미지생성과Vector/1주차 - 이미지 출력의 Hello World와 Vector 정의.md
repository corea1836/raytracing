### 개요: 레이트레이싱 시작에 앞서 간단한 PPM(압축없이 RGB 픽셀 데이터를 저장하는 비트맵 이미지)를 출력하고 Vector 기본기에 대해 알아보자.

#### PPM 출력
이번 주차는 256 x 256 이미지 안에 RGB 값 중 R, B 값을 이용해 간단한 이미지를 출력합니다.
가로축이 왼쪽 -> 오른쪽으로 진행될수록 R의 값이 높아져 Red가 강하게 표현되고,
세로축이 위 -> 아래로 진행될수록 G의 값이 높아져 Green이 강하게 표현될 것 입니다.
두 값이 섞이는 지점은 Yellow(Red + Green) 이 표현되며 아래와 같이 출력됩니다.
![](images/img-1.01-first-ppm-image.png)

#### Vector란?
Vector는 방향과 크기를 나타내는 용어로 숫자의 나열로 표현 가능합니다.
e.g. Vector2 = [1, 2],  Vector3 = [1, 2, 3]
Scala는 Vector와 함께 알아야 하는 개념으로 오직 크기만 표합합니다.
(그래서 오직 1차원만 표현)

#### Vector의 활용
게임에서 Vector는 방향과 위치로 나타낼 수 있습니다.
방향 Vector는 두 지점가의 상대적인 변화([2,1] 지점에서 [3,5] 지점으로 [+1, +4] 만큼 떨어져있다)를 표현합니다.
위치 Vector는 해당 좌표에 표현되는 점으로서 Vector연산의 적용을 받아 다양한 랜더링 연산에 활용 됩니다.
e.g. Scaling, Dot Product
![](images/Pasted%20image%2020261128155743.png)

![](images/Pasted%20image%2020261128160455.png)

#### Vector의 연산
- Vector와 Scala 곱
	- Vector의 각 구성요소에 Scala를 곱해준다.
		- (+)Scala : 같은 방향으로 크기가 커진다.
		- (-) Scala : 반대 방향이 된다.(나눠진 값에 따라 크키가 더 커질 수 있다)
- Vector와 Scala 나누기
	- Vector의 각 구성요소에 Scala를 나눠준다. 같은 방향으로 크기가 작아진다.
		- (+)Scala : 같은 방향으로 크기가 작아진다.
		- (-) Scala : 반대 방향이 된다.(나눠진 값에 따라 크기가 더 작아질 수 있다)

- Vector의 덧셈
	- 각 Vector 구성요소끼리 더한다.
	- 교환법칙이 성립한다.(Va + Bb, Vb + Vb 가 같다.)
- Vector의 뻴셈
	- 각 Vector 구성요소끼리 뺀다.
	- 교환법칙이 성립하지 않는다. 
	  (Va - Vb 는 B -> A 의 방향을 나태내고, Vb - Va는 A -> B 의 방향을 나타낸다.)
- Vector의 길이(크기)
	- 구성요소의 제곱의 합들의 제곱근으로 구한다.

- 단위 Vector
	- 단위 Vector는 Vector의 크기를 1로 만들어 방향정보만 남긴 Vector를 의미한다.
	- Vector의 각 구성요소를 Vector의 길이로 나누어준다.
	  ![](images/Pasted%20image%2020261128163311.png)

- Vector의 내적
	- 다른 Vector끼리의 곱셈
	- 내적공식![](images/Pasted%20image%2020261129002432.png)
	- 내적이 Cos 세타만 사용해도 되는 이유
		- 내적에서 Vector는 길이가 중요하지 않기 때문에 단위 길이를 1로 만들어도 된다.
		- 길이가 1이되고 방향만 남으면 아래와 같이 Cos 만 남는다.
		- ![](images/Pasted%20image%2020261129004125.png)
		  - Cos 세타는 삼각함수에 따라 (-1 ~ +1) 범위의 값이 된다.
		  - ArcCos함수에 Cos 세타 값을 넣으면 각도(degree) 가 나온다.
	- 삼각함수 역시 비싼 연산이기 때문에 사칙연산만(a x c + b x d)으로 내적을 구하는게 유리하다.