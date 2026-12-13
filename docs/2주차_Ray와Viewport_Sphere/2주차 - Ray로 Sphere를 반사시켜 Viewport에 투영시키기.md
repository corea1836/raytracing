이번 주차는 3D 공간에 Sphere를 배치하고 Camera에서 Ray를 쏴 Viewport에 투영해보겠습니다.  
만들 최종 형태는 아래 그림과 같습니다.  
(예제 코드 상 Shpere과 Viewport가 같은 z위치에 있지만, 직관적인 이해를 위해 그림과 같이 배치했습니다.)  
![](images/Pasted%20image%2020261211091120.png)

여기서 잠깐 최종 형태를 코드 관점에서 정리하고 가겠습니다.  
우리는 가상 세계에 배치한 Camera에서 Sphere으로 Ray를 쏴 맞은 지점은 붉은색으로 그 외는 하늘색 그라데이션으로 Viewport에 색칠할 것입니다.  
그리고 우리가 결과로 보는 장면은 Viewport에 색칠된 장면 입니다.  
![](images/Pasted%20image%2020261213015911.png)

이제 코드를 하나씩 따라가보며 원리를 이해해보겠습니다.  
(코드는 디버깅이 가능하도록 ImageHeight를 15로 설정했습니다.(15 * 8 = 120칸))  
### 1. Viewport의 해상도와 크기 정하기
먼저 해상도부터 설정하겠습니다.  
해상도는 Viewport가 몇칸의 픽셀로 이루어질지 정하는 것 입니다.  
Viewport의 종횡비는 16.0/9.0으로 지정했기 때문에 변수로 둔 ImageWidth에 따라 ImageHeight가 됩니다.  
예를들어 Width를 15로 지정했다면 비율에 근사해 Height는 8이 픽셀격자가 됩니다.  

그 다음으로 이 픽셀격자를 실제 3D 세상에 배치할 수 있도록 크기를 정하겠습니다.  
해상도는 정수 i, j를 바탕으로 몇 번째 픽셀이다 라는 정보만 가지기 때문에 실제 크기를 설정해야합니다.  
(나중에 각 픽셀의 중앙에 Ray를 쏴 Hit되는 물체를 판단합니다.)  
미리 변수로 설정한 ViewportHeight(2.0)과 ImageHeight로 정사각형 픽셀 한 칸의 한 변 길이를 구할 수 있습니다. 이를 통해 ViewportWidth를 구합니다.  
지금 예제에서는 15:8해상도에 의해 ViewportHeight = 2.0, ViewportWidth = 3.75가 됩니다.  
![](images/Pasted%20image%2020261213021119.png)

### 2. Camera 배치와 Viewport 좌표 설정
Camera는 원점(0, 0, 0)에 위치 시키고 Viewport는 (0, 0, -1)에 둡니다.  
(가상 Camera, Viewport가 위치한 것으로 실제 객체를 둔 것은 아닙니다.)  
오른손 좌표계에서 z축은 뒤를 가르키므로 Viewport의 z좌표는 -1에 있습니다.  

Viewport의 시작점을 구하려면 ViewportWidth, ViewportHeight를 Vector로 변경합니다.  
ViewportWidth -> ViewportU(3.75, 0, 0) +x축을 향하는 Vector입니다.  
ViewportHeight -> ViewportV(0, -2.0, 0) -y축을 향하는 Vector입니다  
(해상도로 설정한 픽셀 정수 좌표는 아래로 갈수록 증가합니다.  
```c++
for (int j = 0; j < imageHeight; j++) 
```
오른손 좌표계에서 y축은 위로 갈수록 증가하기 때문에 ViewportV의 y축은 반전시킵니다.)  
이제 하나의 픽셀을 다음 픽셀로 이동할 때 3D 세계에서 이동할 좌표를 구할 수 있습니다.  
위에서 구한 픽셀 한 칸 변의 길이를 Vector화 한 것과 동일합니다.  
![](images/Pasted%20image%2020261213141453.png)

Viewport내 픽셀 이동은 좌표와 크기를 통해 시작점을 알 수 있습니다.  
![](images/Pasted%20image%2020261213141518.png)

카메라에서 픽셀의 정중앙을 통해 Ray를 쏜 후, 물체와 부딫힌다면 그 색으로 픽셀을 색칠합니다.  
그리고 Viewport의 각 픽셀의 위치는 0, 0 픽셀과 인덱스 정보를 사용해 구할 수 있습니다.  
![](images/Pasted%20image%2020261213031841.png)

### 3. 픽셀 색칠하기
이제 3D 세상에서 픽셀 위치를 알 수 있기 때문에 Ray를 쏴 부딫힌다면 그 물체의 색으로 Viewport의 픽셀을 색칠할 수 있습니다.  
(Viewport의 픽셀은 Ray가 부딫히는 대상이 아닙니다.)  
A에서 B로 향하는 Vector는 B(x, y, z) - A(x, y, z) 입니다. 카메라가 원점이기 때문에 현재 픽셀의 3D 세상에서 위치와 동일합니다.  
(e.g. Carera -> 픽셀 (6, 3) = (-0.25 - 0, 1.25 - 0, -1 - 0))  
![](images/Pasted%20image%2020261213143845.png)

### 4. Sphere Hit
Camera에서 쏜 Ray가 Sphere에 부딫혔는지 판단해보겠습니다.  
원점Camera)에서 Viewport의 셀 하나씩 순회하면서 셀의 중심으로 Ray를 쏩니다.  
Camera 중심 -> 픽셀 중심이 Ray의 방향이 됩니다.  
```c++
for (int j = 0; j < imageHeight; j++) 
{
	for (int i = 0; i < imageWidth; i++) 
	{
		auto pixelCenter 
			= pixel00Loc + (i * pixelDeltaU) + (j * pixelDetlaV);
		
		...
	}
}
```

우리가 쏠 광선은 끊임없이 진행하는 반 직선입니다.  
```c++
P(t) = Q + td
//Q: 광선의 원점
//t: 변수(시간)
//d: 방향
//P(t): t에 해당하는 Ray 위의 점
```
![](images/Pasted%20image%2020261213173834.png)

이 직선이 3D 세상의 구에 부딫히면 구의 방정식을 만족할 것 입니다.  

구의 방정식은 원점을 중심으로 하는 반지름 r에 대한 방정식 입니다.  
구의 방정식은 원점이 0, 0, 0에 있다고 가정하기 때문에 아래와 변수 생략이 가능합니다.  
```c++
(x - Cx)² + (y - Cy)² + (z - Cz)² = r²

//원점이 0, 0, 0에 있다면
x² + y² + z² = r²
```

우리는 특정 지점에서 구의 중심으로 향하는 백터의 크기와 반지름 크기를 비교하면 특정 점이 구에 포함되는지 알 수 있습니다.  
![](images/Pasted%20image%2020261213175811.png)

우리는 Camera 원점에서 출발한 Ray가 t일 때 특정 지점 P가 구의 방정식을 만족하는지 확인하면 이 Ray아 Sphere를 Hit하는지 알 수 있습니다.  
Hit한다면 그 Viewport의 픽셀은 붉은색으로 색칠합니다.  
```c++
(x - Cx)² + (y - Cy)² + (z - Cz)² = r²
//Vector 방향을 바꿔도 제곱으로 값은 동일함
(Cx - x)² + (Cy - y)² + (Cz - z)² = r²

//Vector 길이² = x, y, z 세 Vector의 길이²
|C − P|² = (Cx − x)² + (Cy − y)² + (Cz − z)²

(C - P)·(C - P) = r²
```
![](images/Pasted%20image%2020261213181749.png)

위에서 도출한 식은 아래와 같이 풀 수 있습니다.  
우리는 P(t) 즉 Ray가 Sphere에 부딫히는 t를 얻고 싶으므로 계속 전개해보겠습니다.  
```c++
(C - P)·(C - P) = r²

//P를 P(t) 형태로 표현 
(C - (Q + td))·(C - (Q + td)) = r²

//t 관점으로 항 분리
(-td + (C - Q))·(-td + (C - Q)) = r²

//내적 분배 및 식 정리(이차 방정식)
t²d² - 2td·(C - Q) + (C - Q)(C - Q) - r² = 0
```

이차 방정식은 코드에서 이렇게 표현됩니다.  
광선은 제곱근 안의 판별식(discriminant)에 의해   
- 양수(두 개의 실수 해)
- 음수(실수 해 없음)
- 0
```c++
//d = 광선의 방향 Vector 
d = r.Direction()
//C = 구의 원점
C = center 
//Q = 광선의 원점 
Q = r.Origin()
//r = 구의 반지름
r = radius
//(C - Q): Ray -> Sphere Vector
oc = center - r.Origin()

//a = d·d
a = Dot(r.Direction(), r.Direction())
//b = -2d·(C - Q)
b = -2.0 * Dot(r.Direciton(), oc)
//c = (C - Q)·(C - Q) - r²
c = Dot(oc, oc) - radius*radius
```

이제 근의 공식을 사용해 t를 구할 수 있습니다.  
```c++
//이차 공식으로 이차 방정식 풀기
t = (-b ± √(b² - 4ac)) / 2a
```

판별식(Discriminant, b² - 4ac)의 값은 양수, 0, 음수일 수 있으며 결과는 아래와 같습니다.  
- 양수: ±의 값이 다름, t는 2개(Sphere를 통과한다)
- 0: ±0, t는 1개(Sphere) 표면을 1번 스치고 지나간다)
- 음수: 실수가 아님, t는 0개(Sphere를 빗나간다)

15x8의 결과는 아래와 같습니다.  
![](images/Pasted%20image%2020261213234749.png)

해상도를 높이면(ImageWidth = 400) 더 정확한 이미지를 얻을 수 있습니다.  
![](images/Pasted%20image%2020261213234900.png)