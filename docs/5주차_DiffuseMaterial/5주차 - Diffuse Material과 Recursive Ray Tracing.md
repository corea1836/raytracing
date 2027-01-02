이번 주차에서는 재질(Material)을 새롭게 구현하겠습니다.  
재질은 물체의 표면에 입혀져 다양한 방식으로 빛을 다룹니다.  
예를들어 확산재질(Diffuse Material)을 가진 종이, 벽 같은 사물은 빛을 랜덤하게 흩어 반사하는 무광재질 입니다.  
금속재질(Metal Material)은 주변 빛을 한 방향으로 반사해 주변이 비쳐보이는 재질 입니다.  
![](images/Pasted%20image%2020261228165927.png)

확산 재질을 적용한 결과물을 미리 보겠습니다.  
![|700](images/Pasted%20image%2020270102175527.png)
### 1. Recursive Ray Tracing
이전주차 까지는 Ray가 물체와 한 번 부딫한 결과를 색으로 표현했습니다.  
하지만 현실 세계에서 빛은 여러 물체에 부딫힌 후 눈에 들어와 다양한 효과를 만들어냅니다.  
코드에서 이런 결과를 반영하기 위해 반사되는 횟수를 늘려 현실 세계와 비슷한 효과를 만들어보겠습니다.  
![](images/Pasted%20image%2020261228222857.png)

현실 세계에서는 빛(광원)에서 빛이 출발해 여러 물체에 부딫히고 그 물체가 유독 많이 반사하는 색이 우리 눈에 보이는 색이 됩니다.  
프로그램에서는 광원을 현실 세계만큼 반사시킬 수 없기 때문에 보고자 하는 화면인 Camera -> Viewport에서 시작한 Ray가 하늘에 닿으면 반사를 마치고 색을 표현해 실제 세계와 유사한 화면을 만들 수 있습니다.  
![](images/Pasted%20image%2020261228230110.png)

여기서 잊으면 안되는 점은 우리는 각각의 Ray마다 재귀적 반사를 적용해야한다는 것 입니다.  
이전 주차까지는 안타알리아싱을 위해 하나의 픽셀 안에서 무작위 Ray 100개를 쏘아 그 픽셀의 색을 결정했습니다. 
여기에 더해 각 Ray의 재귀적 반사를 적용해 반사되는 영역의 색까지 반영한 것이 Recursive Ray Tracing 입니다.  
![](images/Pasted%20image%2020261229073149.png)

```c++
//Camera.h

void Render(const Hittable& world) 
{
	//...
	
	//Viewport 탐색
	for (i .. imageHeight)
	{
		for (j .. imageWidth)
		{
			//Viewport i, j 칸에 anti-alliasing을 위해 100개의 Ray를 쏴 샘플링
			Color color;
			for (k .. samplesPerPixel)
			{
				Ray ray = GetRay(i, j);
				color += RayColor(ray, world);
			}
			
			//Pixel 색칠
			WriteColor(..)
		}
	}
}

Color RayColor(const Ray& ray, const Hittable& world) const 
{
	HitRecord hitRecord;
	
	//표면에 부딫힌 경우
	if (world.Hit(ray, Interval(0.0, Infinity), hitRecord))
	{
		//반사 방향 결정(재질에 따라 다름)
		Vector3 direction = ..
		//Ray를 재귀적으로 반사
		return 0.5 * RayColor(Ray(hitRecord.P, direction), world);
	}
	
	//없으면 하늘색
	//...
}
```

### 2. Reflect Ray(Diffuse Material)
물체에 부딫힌 Ray가 반사되는 방향은 재질마다 다릅니다.(Metal Material은 일정한 방향으로, Diffuse Material은 무작위 방향)  
Diffuse Material은 Ray를 균등한 확률로 모든 방향으로 반사시키기 때문에 최종적으로 무광택 표면이 됩니다.  
이때 일어나는 반사는 부딫힌 물체 외부로 향해야합니다.(Ray가 내부로 들어가면 비치는 모양이 되니까요.)  
![](images/Pasted%20image%2020261230082331.png)

반사 방향이 반구인 이유는 아래와 같습니다.  
1. 반사될 수 있는 모든 방향의 확률이 동일하다.
2. 방향만 고려하기 때문에 길이역시 단위길이로 동일하다.(여기까지 하면 구 형태)
3. Diffuse Material은 물체 외부로 반사시키기 때문에 내부로 향하는 Vector는 고려하지 않는다.
![](images/Pasted%20image%2020261230083403.png)

우리는 가장 간단한 방법인 기각 방법(Rejection Method, 기준을 충족하는 샘플을 얻을 때까지 나쁜 샘플을 버리는 방법)을 사용하겠습니다.  
기각 방법은 아래와 같습니다.  
1. 단위 구 안에 존재하는 무작위 Vector를 만듭니다.
   단위 구 안에 존재하는 Vector는 x² + y² + z² <= r² 을 만족해야하는데, 이를 충족하는 x, y, z를 구하는 간단한 방법을 사용하겠습니다.  
   단위 구를 감싸는 정육면체 안에 무작위 점을 고릅니다.  
   이 점이 단위 구 밖에 있으면 다시 고르고, 표면 혹은 안에 있으면 그 점을 고릅니다.  
2. 이 점(Hit 중심에서 생성한 점으로 향하는 Vector)를 정규화 해 구 표면까지 늘립니다.
3. 반구의 반대편에 있으면 Vector를 뒤집어 밖으로 향하도록 합니다.
   표면의 외향법선과 내적을 통해 올바른 방향으로 변경합니다.![](images/Pasted%20image%2020261230114936.png)

```c++
//Vector.h

Vector3 RandomUnitVector() 
{
	while (true) 
	{
		//-1 ~ 1 범위의 정육면체에서 랜던 Vector 뽑기
		auto p = Vector3::Random(-1.0, 1.0);
		//Vector 길이(x² + y² + z²)
		auto lengthSquared = p.LengthSquared();
		//구 안인지 검사(x² + y² + z² <= 1.0)
		if (1e - 160 < lengthSquared && lengthSquared <= 1.0)
		{
			//구 안이면 UnitVector로 변경
			return p / std::sqrt(lengthSquared);
		}
	}
}

//Ray가 물체에 hit헀을 때 실행
Vector3 RandomOnHemisphere(const Vector3& hitNormal) 
{
	Vector3 unitSphereDirection = RandomUnitVector();
	//부딫힌 표면의 와향법선과 내적을 통해 Ray가 내부를 향한다면 뒤집습니다.
	if (Dot(unitSphereDirection, hitNormal) > 0.0)
	{
		return unitSphereDirection;
	}
	
	return -unitSphereDirection;
}
```

- 부동 소수점 누수
	랜덤 Vector의 범위는 -1 ~ 1 의 double입니다.  
	double은 64비트까지 수용하며 표현 가능한 작은 양수는 약 10⁻³²⁴ 입니다.  
	특시 지수 부분이 10⁻¹⁷⁰ 라면 제곱 시 10⁻³⁴⁰ 가 되어 언더플로우가 발생해 0이 됩니다.  
	때문에 너무 작은 값이 되지 않도록 미리 걸러야 합니다.
	```c++
//언더플로우 발생 코드
Vector3 RandomUnitVector() 
{
	while (true) 
	{
		auto p = Vector3::Random(-1.0, 1.0); //1e-170이 나왔다 가정
		
		auto lengthSquared = p.LengthSquared(); //x²+y²+z² = 0 <- 언더플로우발생
		
		//1e - 160 < lengthSquared 검사가 없으면 언더플로우가 발생해도 진행
		if (lengthSquared <= 1.0)
		{
			return p / std::sqrt(lengthSquared); //1e-170 / 0 = 무한대
		}
	}
}
	```

### 3. Write Diffuse Material
흰색 확산 재질은 광선이 가져온 색을 100% 유지합니다.  
검은색 재질은 광선의 색을 0% 유지합니다.  
광선이 재귀적으로 반사되어 누적한 색은 Camera의 RayColor 함수에서 유지할 비율을 결정합니다.  
첫 재질의 구현으로 50%의 회색 구를 랜더링하겠습니다.  
```c++
//Camera.h

Color RayColor(const Ray& ray, const Hittable& world) const 
{
	HitRecord hitRecord;
	
	if (world.Hit(ray, Interval(0.0, Infinity), hitRecord)) 
	{
		//Ray Hit 시 Random Vector 생성
		Vector3 direction = RandomOnHemisphere(hitRecord.normal);
		//재귀적으로 Ray생성 및 누적한 결과를 50% 반영
		return 0.5 * RayColor(Ray(hitRecord.P, direction), world);
	}
	
	//...
}
```
![](images/Pasted%20image%2020261230183947.png)

기본적인 구현은 끝났습니다. 다만, 약간의 문제를 수정해 더욱 깔끔한 이미지를 얻어보겠습니다.  
### 4. Limiting the Number of Child Rays
현재 발사된 Ray는 아무것도 맞히지 못했을때만 멈춥니다.  
예제는 단순한 구 2개만 존재하므로 그럴일이 없겠지만, 자칫 StackOverflow가 발생할 위험이 있습니다.  
따라서 최대 재귀 깊이를 제한하는 방법으로 이 문제를 해결하겠습니다.  
최대 깊이를 50으로 제한했지만 단순한 케이스이기 때문에 동일한 결과가 나옵니다.  
![](images/Pasted%20image%2020261230184718.png)

### 5. Fixing Shadow Acne
Shadow Acne는 반사된 Ray가 방금 맞은 표면에 다시 부딫혀, 표면에 어두운 얼룩이 생기는 현상입니다.  
즉, 그림자 질 곳이 아닌데 그림자가 생기는 문제입니다.  
hit한 point를 double 타입으로 계산할 때 판별식의 제곱근, root 계산 시 나눗셈 등에서 자리수 초과로 인해 더 큰 값이 나와 구 안쪽에 point가 찍히면 발생합니다.  
![](images/Pasted%20image%2020261230230344.png)

해결 방법은 Ray가 Hit한 시점인 t를 일정 값 이상일때만 인정하는 것 입니다.  
![](images/Pasted%20image%2020261231070725.png)
```c++
//Camera.h
Color RayColor(...)
{
	//...
		if (world.Hit(ray, Interval(0.001, Infinity), hitRecord))
		{
			//...
		}
}
```

Shadow Acne가 없어진 깔끔한 이미지를 얻을 수 있습니다.  
![|652](images/Pasted%20image%2020261230232304.png)

### 6. True Lambertian Reflection
Lambertian Reflection은 실제 재질에 더욱 가깝게 표현하는 방법입니다.  
현재 확산 방법은 반구 영역에 동일한 확률로 고르게 퍼집니다.  
Lambertian 분포는 정면(법선 방향)의 색을 더 높은 확률로 반영해 실물에 가까운 재질을 만들어냅니다.  
밝은 부분은 더 밝게, 어두운 부분은 더 어둡게 반영합니다.  
![](images/Pasted%20image%2020270102170428.png)

Lambertian 분포는 어떻게 만들까요?  
법선 Vector에 무작위 단위 Vector를 추가해 분포를 만듭니다.  
빛이 충돌한 지점 P에서 출발하는 표면 법선 N(단위 Vector)이 있다고 가정해봅시다.  
이를 반지름으로 가지는 구는 충돌지점 기준으로 두 개 생성할 수 있습니다.  
(P + N, P - N)
![](images/Pasted%20image%2020270102171832.png)

법선을 기준으로 생각해보면 중심이 P + N에 있는 구가 표면 외부에 있는 단위 구입니다.  
외부로 향하는 단위 구안에 무작위 점(S)을 선택하고, 충돌지점(P)에서 S로 향하는 백터를 구하면 Lambertian 분포에 해당하는 Vector를 구할 수 있습니다.  
![](images/Pasted%20image%2020270102172042.png)
```c++
//Camera.h

Color RayColor(...) 
{
//...
	if (world.Hit(ray, Interval(0.001, Infinity), hitRecord))
	{
		//N + S             N                  S
		Vector3 direction = hitRecord.Normal + RandomUnitVector();
		return 0.5 * RayColor(Ray(hitRecord.P, direction), depth - 1, world);
	}
}
```

Lambertian 분포 적용 전  
![|652](images/Pasted%20image%2020261230232304.png)

Lambertian 분포 적용 후
![|655](images/Pasted%20image%2020270102172524.png)

결과물을 보면 물체의 그림자와 하늘이 더욱 뚜렷해집니다.  

### 7. Gamma Correction
대부분 프로그램은 이미지가 감마 보정 되었다고 가정합니다.  
(파일에 저장된 색이 이미 제곱근쯤으로 바뀌었다고 믿습니다.)  
예를들어 결과물인 image.ppm에 회색을 표현하기 위해 (128, 128, 128)로 저장되어 있다고 가정하겠습니다.  
우리는 약 0.5% 정도니 회색으로 생각하지만, 프로그램은 이게 srqt가 적용된 값으로 생각해 제곱해서 되돌립니다.  0.5 x 0.5 = 0.25(25%)  
그래서 회색으로 표현하고 싶지만 더 어둡게 표현됩니다.  
이를 보정하기 위해 데이터를 저장하기 전에 감마 공간(제곱근이 되어있다고 믿는 영역) 을 고려해 저장하겠습니다.  
프로그램이 제곱해서 출력할 것이기 때문에 우리는 저장을 제곱근을 미리 해두고 저장하면 원하는 이미지를 얻을 수 있습니다.  
```c++
//Color.h
inline double LinearToGamma(double linearComponent)  
{  
    if (linearComponent > 0.0)  
    {  
        return std::sqrt(linearComponent);  
    }  
  
    return 0.0;  
}  
  
void WriteColor(std::ostream& out, const Color& pixelColor)  
{  
    auto red = pixelColor.X();  
    auto green = pixelColor.Y();  
    auto blue = pixelColor.Z();  
  
    red = LinearToGamma(red);  
    blue = LinearToGamma(blue);  
    green = LinearToGamma(green);
    //...
}
```

더 밝은 회색으로 표현된 결과물을 얻을 수 있습니다.  
![](images/Pasted%20image%2020270102175527.png)