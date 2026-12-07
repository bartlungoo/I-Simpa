#include "sppsTypes.h"


#ifdef __USE_BOOST_RANDOM_GENERATOR__

#include <boost/random/lagged_fibonacci.hpp>
#include <boost/random/uniform_real.hpp>
#include <boost/random/variate_generator.hpp>


//base_generator_type correspond au g�n�rateur al�atoire choisi
typedef boost::lagged_fibonacci607 base_generator_type;

namespace {
	/**
	 * Random stream owned by one thread.
	 *
	 * The release build computes each frequency band in its own thread. A single
	 * global generator was read and refilled by all of those threads without any
	 * lock, which is a data race. Each thread now owns its generator; a thread
	 * that never seeds it starts from the same default state as the former
	 * global generator, so single-threaded runs draw exactly the same values.
	 */
	struct RandomStream
	{
		base_generator_type generator;
		// Uniform random number distribution which produces "double"
		// values between 0 and 1 (0 inclusive, 1 exclusive).
		boost::uniform_real<> uni_dist;
		boost::variate_generator<base_generator_type&, boost::uniform_real<> > uni;
		RandomStream() : generator(), uni_dist(0,1), uni(generator, uni_dist) {}
	};

	thread_local RandomStream randomStream;
}

float GetRandValue()
{
	return randomStream.uni();
}

void SetRandSeed(uint32_t seed) {
	randomStream.generator.seed(seed);
}


#endif