#include <catch2/catch_test_macros.hpp>
#include <TDEngine2.h>


using namespace TDEngine2;


TEST_CASE("TMatrix4 Tests")
{
	SECTION("TestEqualityOperator_PassSameMatrices_ReturnsTrue")
	{
		/// first is an expected, second is actual result
		std::tuple<TMatrix4, TMatrix4> testCases[]
		{
			{ IdentityMatrix4, IdentityMatrix4 },
			{ ZeroMatrix4, ZeroMatrix4 },
		};

		for (auto&& currCase : testCases)
		{
			REQUIRE(std::get<0>(currCase) == std::get<1>(currCase));
			REQUIRE(!(std::get<0>(currCase) != std::get<1>(currCase)));
		}
	}

	SECTION("TestEqualityOperator_PassDifferentMatrices_ReturnsFalse")
	{
		/// first is an expected, second is actual result
		std::tuple<TMatrix4, TMatrix4> testCases[]
		{
			{ IdentityMatrix4, ZeroMatrix4 },
			{ TMatrix4(TVector4(0.96f, 1.0f, -5.0f, 1.0f)), IdentityMatrix4 },
		};

		for (auto&& currCase : testCases)
		{
			REQUIRE(std::get<0>(currCase) != std::get<1>(currCase));
			REQUIRE(!(std::get<0>(currCase) == std::get<1>(currCase)));
		}
	}

	SECTION("TestInverse_PassInvertibleMatrix_ReturnsCorrectNonZeroMatrix")
	{
		/// first is an expected, second is actual result
		std::tuple<TMatrix4, TMatrix4> testCases[]
		{
			{ IdentityMatrix4, IdentityMatrix4 },
			{ TMatrix4(TVector4(1.0f, 2.0f, 3.0f, 4.0f)), TMatrix4(TVector4(1.0f, 1.0f / 2.0f, 1.0f / 3.0f, 1.0f / 4.0f)) },
			{ TranslationMatrix(TVector3(1.0f, 2.0f, 3.0f)), TranslationMatrix(TVector3(-1.0f, -2.0f, -3.0f)) },
			{ 
				TMatrix4(-2.703023f, 1.233540f, -47.567623f, -5.3724935f,
						 47.243594f, -5.618866f, -2.830377f, -28.876468f,
						 5.682177f, 47.312709f, 0.903921f, 14.569180f,
						 0.0f, 0.0f, 0.0f, 1.0f),
				TMatrix4(-0.00119f, 0.020798f, 0.002501f, 0.557742f,
						 0.000543f, -0.002474f, 0.020828f, -0.37197f, 
						-0.020941f, -0.001246f, 0.000398f, -0.154284f, 
						0.0f, 0.0f, 0.0f, 1.0f) 
			},
		};

		for (auto&& currCase : testCases)
		{
			const F32 det = Det(std::get<1>(currCase));
			REQUIRE(CMathUtils::Abs(det) > 0.0f);

			const TMatrix4 invertedMat = Inverse(std::get<1>(currCase));
			REQUIRE(std::get<0>(currCase) == invertedMat);
		}
	}

	SECTION("TestRotationMatrix_PassCorrectQuaternion_ReturnsCorrectRotationMatrix")
	{
		/// first is an expected, second is actual result
		std::tuple<TMatrix4, TQuaternion> testCases[]
		{
			{ IdentityMatrix4, UnitQuaternion },
			{ 
				TMatrix4(1.0f, 0.0f, 0.0f, 0.0f,
						 0.0f, 0.0f, -1.0f, 0.0f, 
						 0.0f, 1.0f, 0.0f, 0.0f, 
						 0.0f, 0.0f, 0.0f, 1.0f), 
				TQuaternion(1.0f, 0.0f, 0.0f, 1.0f) 
			},
			{ 
				TMatrix4(0.0f, 0.0f, 1.0f, 0.0f,
						 0.0f, 1.0f, 0.0f, 0.0f, 
						 -1.0f, 0.0f, 0.0f, 0.0f, 
						 0.0f, 0.0f, 0.0f, 1.0f), 
				TQuaternion(0.0f, 1.0f, 0.0f, 1.0f) 
			},
			{ 
				TMatrix4(0.0f, -1.0f, 0.0f, 0.0f,
						 1.0f, 0.0f, 0.0f, 0.0f,
						 0.0f, 0.0f, 1.0f, 0.0f, 
						 0.0f, 0.0f, 0.0f, 1.0f),
				TQuaternion(0.0f, 0.0f, 1.0f, 1.0f) 
			},
			{ 
				TMatrix4(0.333f, -0.667f, 0.667f, 0.0f,
						 0.667f, -0.333f, -0.667f, 0.0f, 
						 0.667f, 0.667f, 0.333f, 0.0f, 
						 0.0f, 0.0f, 0.0f, 1.0f), 
				TQuaternion(1.0f, 0.0f, 1.0f, 1.0f)
			},
			{ 
				TMatrix4(0.0f, 0.0f, 1.0f, 0.0f,
						 1.0f, 0.0f, 0.0f, 0.0f,
						 0.0f, 1.0f, 0.0f, 0.0f, 
						 0.0f, 0.0f, 0.0f, 1.0f), 
				TQuaternion(1.0f, 1.0f, 1.0f, 1.0f) 
			},
			{ 
				TMatrix4(-0.333f, -0.667f, 0.667f, 0.0f, 
						 0.667f, 0.333f, 0.667f, 0.0f, 
						 -0.667f, 0.667f, 0.333f, 0.0f,
						 0.0f, 0.0f, 0.0f, 1.0f), 
				TQuaternion(0.0f, 1.0f, 1.0f, 1.0f)
			},
		};

		for (auto&& currCase : testCases)
		{
			REQUIRE(std::get<TMatrix4>(currCase) == RotationMatrix(std::get<TQuaternion>(currCase)));
		}
	}
}


TEST_CASE("OrthographicProjection Tests")
{
	SECTION("TestOrthographicProj_NearAndFarPlanesAreMappedToNDCBounds")
	{
		const F32 zn = 0.1f;
		const F32 zf = 100.5f;

		const std::tuple<F32, F32> ndcRanges[]
		{
			{ 0.0f, 1.0f },
			{ -1.0f, 1.0f },
		};

		for (auto&& currRange : ndcRanges)
		{
			const F32 zNDCMin = std::get<0>(currRange);
			const F32 zNDCMax = std::get<1>(currRange);

			const TMatrix4 proj = OrthographicProj(-4.0f, 3.0f, 4.0f, -3.0f, zn, zf, zNDCMin, zNDCMax, -1.0f);

			const TVector4 nearPoint = proj * TVector4(0.0f, 0.0f, zn, 1.0f);
			const TVector4 farPoint  = proj * TVector4(0.0f, 0.0f, zf, 1.0f);
			const TVector4 midPoint  = proj * TVector4(0.0f, 0.0f, 0.5f * (zn + zf), 1.0f);

			REQUIRE(CMathUtils::Abs(nearPoint.z - zNDCMin) < 1e-4f);
			REQUIRE(CMathUtils::Abs(farPoint.z - zNDCMax) < 1e-4f);
			REQUIRE(CMathUtils::Abs(midPoint.z - 0.5f * (zNDCMin + zNDCMax)) < 1e-4f);

			REQUIRE(CMathUtils::Abs(nearPoint.w - 1.0f) < 1e-4f);
			REQUIRE(CMathUtils::Abs(farPoint.w - 1.0f) < 1e-4f);
		}
	}

	SECTION("TestOrthographicProj_AsymmetricBoundsAndNonSquareExtents_MapCornersToNDCEdges")
	{
		const F32 left = -2.0f;
		const F32 right = 6.0f;
		const F32 bottom = -1.0f;
		const F32 top = 3.0f;
		const F32 zn = 0.1f;
		const F32 zf = 50.0f;

		const TMatrix4 proj = OrthographicProj(left, top, right, bottom, zn, zf, 0.0f, 1.0f, -1.0f);

		const F32 width = right - left;   ///< 8.0f
		const F32 height = top - bottom;  ///< 4.0f

		REQUIRE(CMathUtils::Abs(proj.m[0][0] - 2.0f / width) < 1e-4f);
		REQUIRE(CMathUtils::Abs(proj.m[1][1] - 2.0f / height) < 1e-4f);
		REQUIRE(CMathUtils::Abs(proj.m[0][0] - proj.m[1][1]) > 1e-3f); ///< Non-square extents must produce different X/Y scales

		const TVector4 leftTop = proj * TVector4(left, top, 0.5f * (zn + zf), 1.0f);
		const TVector4 rightBottom = proj * TVector4(right, bottom, 0.5f * (zn + zf), 1.0f);
		const TVector4 center = proj * TVector4(0.5f * (left + right), 0.5f * (top + bottom), 0.5f * (zn + zf), 1.0f);

		REQUIRE(CMathUtils::Abs(leftTop.x - (-1.0f)) < 1e-4f);
		REQUIRE(CMathUtils::Abs(leftTop.y - 1.0f) < 1e-4f);
		REQUIRE(CMathUtils::Abs(rightBottom.x - 1.0f) < 1e-4f);
		REQUIRE(CMathUtils::Abs(rightBottom.y - (-1.0f)) < 1e-4f);
		REQUIRE(CMathUtils::Abs(center.x) < 1e-4f);
		REQUIRE(CMathUtils::Abs(center.y) < 1e-4f);
	}

	SECTION("TestOrthographicProj_DepthlessFlag_ProjectsAnyDepthToConstantZ")
	{
		const F32 zn = 0.1f;
		const F32 zf = 100.5f;
		const F32 expectedConstantZ = 0.5f * (zn + zf);

		const TMatrix4 proj = OrthographicProj(-4.0f, 3.0f, 4.0f, -3.0f, zn, zf, 0.0f, 1.0f, -1.0f, true);

		const F32 testDepths[] { zn, 0.5f * (zn + zf), zf, 10.0f };

		for (F32 currZ : testDepths)
		{
			const TVector4 projected = proj * TVector4(0.5f, -0.25f, currZ, 1.0f);

			REQUIRE(CMathUtils::Abs(projected.z - expectedConstantZ) < 1e-4f);
			REQUIRE(CMathUtils::Abs(projected.w - 1.0f) < 1e-4f);
			REQUIRE(CMathUtils::Abs(projected.x - (2.0f / 8.0f) * 0.5f) < 1e-4f);
			REQUIRE(CMathUtils::Abs(projected.y - (-0.25f / 3.0f)) < 1e-4f);
		}
	}
}