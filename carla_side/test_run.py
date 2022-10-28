from MyWorld import MyWorld
import carla
import argparse
# To import a basic agent
from agents.navigation.behavior_agent import BehaviorAgent  # pylint: disable=import-error
from agents.navigation.basic_agent import BasicAgent  # pylint: disable=import-error
from agents.navigation.basic_follower import BasicFollower  # pylint: disable=import-error
from CarlaInetActor import CarlaInetActor

Tester=MyWorld()
Tester.carla_inet_manager.start_simulation()
