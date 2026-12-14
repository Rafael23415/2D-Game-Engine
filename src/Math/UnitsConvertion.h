#pragma once

class UnitsConvertion
{
public:
	template<typename T>
	static T PixelsToMeters(T&& pixels)
	{
		return pixels / PPM;
	}

	template<typename T>
	static T MetersToPixels(T&& meters)
	{
		return meters * PPM;
	}

private:
	static constexpr float PPM = 32.0f;
};
