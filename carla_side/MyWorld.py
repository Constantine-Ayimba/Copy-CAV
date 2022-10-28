import random
import carla
from carla import libcarla, ActorBlueprint
import os
import math
import sys

import json

from subprocess import call
from CarlaInetActor import CarlaInetActor
from CarlaInetManager import CarlaInetManager
from OMNeTWorldListener import OMNeTWorldListener, SimulatorStatus

from agents.navigation.behavior_agent import BehaviorAgent  # pylint: disable=import-error
from agents.navigation.basic_agent import BasicAgent  # pylint: disable=import-error
from agents.navigation.basic_follower import BasicFollower  # pylint: disable=import-error

from subprocess import check_output

from carla import VehicleControl
from carla import VehicleLightState as vls
import logging


class MyWorld(OMNeTWorldListener):
    def __init__(self):
        self.carla_inet_manager = CarlaInetManager(5555, self)

        self.client = self.sim_world = self.carla_map = None
        self.sim_time_limit=-1
        self.carla_id_dict = dict()
        self.carla_inet_actors = dict()
        self.carla_actors = dict()
        self.carla_agents = dict()
        self.general_status = dict()
        self.meeting_point = None
        self.start_follower=False
        self.leader_Chosen=False
        self.follow_path=False
        self.timeAtStartFollower=-1.0
        self.distances=dict()
        self.ChosenActorID=""
        self.FinishSims=False
        self.FinishSent=False

    def on_finished_creation_omnet_world(self, run_id, seed, carla_timestep, sim_time_limit, custom_params) -> (float, SimulatorStatus):
        #random.seed(seed)

        host = custom_params['host']
        port =int(custom_params['port'])
        timeout = int(custom_params['timeout'])
        world = custom_params['world']  # Retrieve for example from custom_params
        
        self.sim_time_limit=int(sim_time_limit)
        

        client: libcarla.Client = carla.Client(host, port)
        client.set_timeout(timeout)
        sim_world = client.load_world(world)

        settings = sim_world.get_settings()
        settings.synchronous_mode = True
        settings.fixed_delta_seconds = carla_timestep
        settings.no_rendering_mode = True  # Retrieve for example from custom_params
        sim_world.apply_settings(settings)
        traffic_manager = client.get_trafficmanager()
        traffic_manager.set_synchronous_mode(True)
        #traffic_manager.set_random_device_seed(seed)

        client.reload_world(False)  # Reload map keeping the world settings
        sim_world.set_weather(carla.WeatherParameters.ClearSunset)

        sim_world.tick()
        self.client, self.sim_world = client, sim_world
        self.simulation_at_end = False
        self.carla_map = self.sim_world.get_map()
        carla_timestamp=self.sim_world.get_snapshot().timestamp.elapsed_seconds
        sim_status=SimulatorStatus.RUNNING
        return carla_timestamp,sim_status

    def on_static_actor_created(self, actor_id: str, actor_type: str, actor_config: dict) -> (float, CarlaInetActor):
        #print(f"actor_id: {actor_id}, actor_type:{actor_type},actor_config:{actor_config}")
        if actor_type == 'car':  # and actor_id == 'car_1':
            #seed_value = random.randrange(sys.maxsize)
            #
            #random.seed(seed_value)
            
            spawn_point = actor_config['spawn_point']
            orient=actor_config['yaw']
            car_pos=actor_config['car_pos']
            good_point=carla.Transform(carla.Location(x=float(spawn_point.split(',')[0]), y=float(spawn_point.split(',')[1]), z=float(spawn_point.split(',')[2])), carla.Rotation(pitch=0.000000, yaw=float(orient), roll=0.000000))
            
            agentValues=['aggressive','cautious','extra','normal']
            agent_type = random.choice(agentValues)#actor_config['agent_type']
                        
            models = ['dodge', 'audi', 'model3', 'mini', 'mustang', 'lincoln', 'prius', 'nissan', 'crown', 'impala']
            bp_lib = []
            for vehicle in self.sim_world.get_blueprint_library().filter('*vehicle*'):
                if any(model in vehicle.id for model in models):
                    bp_lib.append(vehicle)
            
            if car_pos == "Lead":
                blueprint = random.choice(bp_lib) 
                destination = carla.Location(x=239.7, y=-246.3, z=0.0)
                self.meeting_point=destination
            else:
                blueprint = self.sim_world.get_blueprint_library().filter('model3')[0]
                #destination = carla.Location(x=227.8, y=-246.0, z=0.0)
            
            # Attach sensors

            #response = self.client.apply_batch_sync([carla.command.SpawnActor(blueprint, good_point)])[0]
            
            #carla_actor = self.sim_world.get_actor(response.actor_id)
            carla_actor = self.sim_world.spawn_actor(blueprint, good_point)
            self.client.apply_batch_sync([carla.command.ApplyVehicleControl(carla_actor.id, VehicleControl())])
            self.sim_world.tick()
            
        elif actor_type == 'pedestrian':
            carla_actor = ...
        else:
            raise RuntimeError(f'I don\'t know this type {actor_type}')

        carla_inet_actor = CarlaInetActor(carla_actor, True)        
        
        self.carla_inet_actors[actor_id] = carla_inet_actor
        self.carla_actors[actor_id] = carla_actor
        self.carla_id_dict[actor_id]=carla_actor.id
        if actor_type == 'car': 
            if car_pos == "Lead":
                agent = BehaviorAgent(carla_actor, behavior=agent_type)            
                agent.ignore_traffic_lights()
                agent.set_destination(destination)
                self.carla_agents[actor_id] = agent
            else:
                agent = BasicFollower(carla_actor)
                agent.set_target_speed(80.0)                
                agent.ignore_traffic_lights()
                self.carla_agents["car[4]"] = agent 
        return self.sim_world.get_snapshot().timestamp.elapsed_seconds, carla_inet_actor

    def on_carla_simulation_step(self, timestamp) -> SimulatorStatus:
        self.sim_world.tick()        
        # Do all the things, save actors data
        #print(f"self.carla_inet_actors: {self.carla_inet_actors}, self.carla_agents:{self.carla_agents}")
        if  (self.sim_time_limit >0 and timestamp > self. sim_time_limit ):  # ts_limit
            return SimulatorStatus.FINISHED_OK
        else: 
            blnSkipStep=False
            for agt in self.carla_agents.keys():
                agenti =  self.carla_agents[agt]
                
                #if agt=="car[4]" and self.follow_path: 
                #    print(f"\r\n Diff from self.timeAtStartFollower: {(self.sim_world.get_snapshot().timestamp.elapsed_seconds-self.timeAtStartFollower)}\r\n")
                #    if (not agenti.done()):                        
                #        agenti.set_new_destination(10,2.5,1)
                #        blnSkipStep=True
                #        print(f"\r\nNew target Set: {agt}\r\n")
                if self.start_follower and agt!="car[4]":
                    SpaceDiff=math.sqrt(abs((self.distances[agt][0]-self.distances['car[4]'][0])**2+(self.distances[agt][1]-self.distances['car[4]'][1])**2+(self.distances[agt][2]-self.distances['car[4]'][2])**2))                    
                if agenti.done():                    
                    if agt!="car[4]":
                        if self.follow_path and SpaceDiff<30.0:
                            self.simulation_at_end = True
                        else:
                            self.start_follower = True
                            SpaceDiff=math.sqrt(abs((self.distances[agt][0]-self.distances['car[4]'][0])**2+(self.distances[agt][1]-self.distances['car[4]'][1])**2+(self.distances[agt][2]-self.distances['car[4]'][2])**2))                        
                            if ("car[4]" in self.carla_agents.keys()):
                                print(f"\r\n Diff in Space: {SpaceDiff}...\r\n")
                                if self.follow_path or abs(SpaceDiff)<10.0:
                                    self.timeAtStartFollower=self.sim_world.get_snapshot().timestamp.elapsed_seconds                            
                                    #agenti.set_destination(carla.Location(x=-448.2, y=342.0, z=0.0))
                                    agenti.set_destination(carla.Location(x=-17.1, y=96.9, z=-0.0))
                                    self.follow_path=True                                    
                                    self.generate_traffic()
                    else:
                        if len(self.carla_agents.keys())>1:
                            agenti.set_new_destination(10,2.5,1)                            
                else:
                    if agt!="car[4]" or (agt=="car[4]" and self.follow_path==False and self.start_follower):                                          
                        control = agenti.run_step()
                        print(f"self.follow_path?: {self.follow_path}") 
                        if self.follow_path and SpaceDiff>20.0:                            
                            control.throttle = 0.0
                            control.brake = agenti._max_brake
                            control.hand_brake = False
                        
                        self.carla_inet_actors[agt]._carla_actor.apply_control(control) 
                    else:
                        if self.follow_path:
                            if len(self.carla_agents.keys())>1:
                                print(f"Running STEP: {agt}")
                                control = agenti.run_step()
                                self.carla_inet_actors[agt]._carla_actor.apply_control(control)
                            else:
                                self.simulation_at_end = True
                                print(f"\r\nFINISHED SIMULATION: {agenti.get_local_planner()._waypoints_queue[-1][0]}\r\n") 
                                if self.FinishSims:                                
                                    print(f"\r\nFINISHED SIMULATION: {agt}\r\n")
                                    return SimulatorStatus.FINISHED_OK                                
            if self.simulation_at_end and len(self.carla_agents.keys())>1: 
                if self.carla_actors[self.ChosenActorID] is not None:
                    LeaderName=self.ChosenActorID
                    self.carla_inet_manager.remove_actor(LeaderName)
                    self.carla_actors[LeaderName].destroy()
                    del self.carla_actors[LeaderName]
                    del self.carla_id_dict[LeaderName]
                    del self.carla_inet_actors[LeaderName]
                    del self.carla_agents[LeaderName] 
                    print(f"\r\nDestroyed: {LeaderName}\r\n")
            return SimulatorStatus.RUNNING
    
    def generate_traffic(self):
        models = ['dodge', 'audi', 'model3', 'mini', 'mustang', 'lincoln', 'prius', 'nissan', 'crown', 'impala']
        bp_lib = []
        for vehicle in self.sim_world.get_blueprint_library().filter('*vehicle*'):
            if any(model in vehicle.id for model in models):
                bp_lib.append(vehicle)
        
        spawn_points = self.sim_world.get_map().get_spawn_points()
        number_of_spawn_points = len(spawn_points)
        
        SpawnActor = carla.command.SpawnActor
        SetAutopilot = carla.command.SetAutopilot
        SetVehicleLightState = carla.command.SetVehicleLightState
        FutureActor = carla.command.FutureActor

        # --------------
        # Spawn vehicles
        # --------------
        n=30
        batch = []
        for n, transform in enumerate(spawn_points):
            if n >=30:
                break
            blueprint = random.choice(bp_lib)
            if blueprint.has_attribute('color'):
                color = random.choice(blueprint.get_attribute('color').recommended_values)
                blueprint.set_attribute('color', color)
            if blueprint.has_attribute('driver_id'):
                driver_id = random.choice(blueprint.get_attribute('driver_id').recommended_values)
                blueprint.set_attribute('driver_id', driver_id)
            
            blueprint.set_attribute('role_name', 'autopilot')
            
            traffic_manager=self.client.get_trafficmanager()
            # spawn the cars and set their autopilot and light state all together
            batch.append(SpawnActor(blueprint, transform).then(SetAutopilot(FutureActor, True, traffic_manager.get_port())))
            carla_actor = self.sim_world.spawn_actor(blueprint, transform)
            carla_actor.set_autopilot()
            self.client.apply_batch_sync([carla.command.ApplyVehicleControl(carla_actor.id, VehicleControl())])
            self.carla_inet_manager.add_dynamic_actor("auto_"+str(carla_actor.id),CarlaInetActor(carla_actor, False))

    
    def on_generic_message(self, timestamp, user_defined_message) -> (SimulatorStatus, dict):
        # Handle the action of the actors in the world (apply_commands, calc_instruction)
        # es: apply_commands with id command_12 to actor with id active_actor_14
        #if user_defined_message['msg_type'] == 'car_action':
        
        msg_to_send = dict()
        #specific_action = user_defined_message['action']  # apply_commands
        #command_id = user_defined_message['command_id']
        actor_id = user_defined_message['actor_id']
        
        timestamp = self.sim_world.get_snapshot().timestamp.elapsed_seconds
        actor_snapshot = self.sim_world.get_snapshot().find(self.carla_id_dict[actor_id])        
        
        
        diffM=abs(self.meeting_point.x-actor_snapshot.get_transform().location.x)**2
        diffM+=abs(self.meeting_point.y-actor_snapshot.get_transform().location.y)**2
        diffM+=abs(self.meeting_point.z-actor_snapshot.get_transform().location.z)**2
        
        self.distances[actor_id]=[actor_snapshot.get_transform().location.x,actor_snapshot.get_transform().location.y,actor_snapshot.get_transform().location.z]
        
        msg_to_send['timestamp'] = timestamp
        msg_to_send['END'] = 0
        msg_to_send['SPACE'] = 0
        msg_to_send['StartedAt'] = self.timeAtStartFollower
        actor_snapshot.get_velocity()

        vel = actor_snapshot.get_velocity()
        velocidad = math.sqrt(vel.x**2 + vel.y**2 + vel.z**2)
        acc=actor_snapshot.get_acceleration()
        acceleration=math.sqrt(acc.x**2 + acc.y**2 + acc.z**2)
        
        msg_to_send['carla_id'] = self.carla_id_dict[actor_id]
        msg_to_send['velocity'] = velocidad
        msg_to_send['acceleration'] = acceleration
        if len(user_defined_message['user_defined']) == 0:             
            RpmRatio=self.carla_actors[actor_id].get_physics_control().max_rpm/3600.0
            locationData=actor_snapshot.get_transform().location

            """
            status = self.general_status[command_id]
            action_to_call = getattr(self.carla_inet_actors[user_defined_message[actor_id]], specific_action)(*status)
            action_to_call()
            """
                        
            msg_to_send['RpmRatio'] = RpmRatio
            msg_to_send['x_ord'] = locationData.x
            msg_to_send['y_ord'] = locationData.y
            msg_to_send['z_ord'] = locationData.z
            msg_to_send['Tow'] = 0
                        
            if self.start_follower:
                msg_to_send['Tow'] = 1
                
            if actor_id=="car[4]" and self.simulation_at_end:
                msg_to_send['END'] = 1
                if self.FinishSent:
                    msg_to_send['END'] = 2
                    self.FinishSims=True                
        else:
            json_data = json.loads(user_defined_message['user_defined'])            
            if actor_id=="car[4]" and self.start_follower:
                if self.follow_path: 
                    SpaceDiff=math.sqrt(abs((self.distances[self.ChosenActorID][0]-self.distances['car[4]'][0])**2+(self.distances[self.ChosenActorID][1]-self.distances['car[4]'][1])**2+(self.distances[self.ChosenActorID][2]-self.distances['car[4]'][2])**2))
                    msg_to_send['SPACE'] = SpaceDiff
                    if self.simulation_at_end:
                        msg_to_send['END'] = 1
                
                if int(json_data[-1]['EndSim'])==1:
                    self.FinishSims=True
                    strCommand="cd /data/ayimba/simu5G/simulations/NR/carla; ./RewardThis.py "+json_data[-1]['ARGS']
                    print(f"\r\n WRITING RECORD: {strCommand} \r\n")
                    call(strCommand,shell=True)
                    self.FinishSent = True
                else:
                    self.carla_agents["car[4]"].loadCrumbs(json_data)
                    
                print(f"\r\n End Sims: {int(json_data[-1]['EndSim'])} \r\n")
                #if self.carla_agents[actor_id].done():
                #    self.carla_agents[actor_id].set_destination(carla.Location(x=float(json_data[-1]['x_ord']), y=float(json_data[-1]['y_ord']), z=float(json_data[-1]['z_ord'])))
                #    print(f"\r\n Updating Target... \r\n")
            else:
                if int(json_data['chosen_ID']) == self.carla_id_dict[actor_id]: self.ChosenActorID=actor_id
                
                if int(json_data['chosen_ID']) != self.carla_id_dict[actor_id] and actor_id!="car[4]":
                    self.ChosenID=int(json_data['chosen_ID']) 
                    self.leader_Chosen=True
                    self.carla_agents["car[4]"].set_destination(carla.Location(x=-219.2,y=-246.2,z=0.0))
                    if self.carla_actors[actor_id] is not None:
                        self.carla_inet_manager.remove_actor(actor_id)
                        self.carla_actors[actor_id].destroy()
                        del self.carla_actors[actor_id]
                        del self.carla_id_dict[actor_id]
                        del self.carla_inet_actors[actor_id]
                        del self.carla_agents[actor_id] 
                        print(f"\r\nDestroyed: {actor_id}\r\n")
        return SimulatorStatus.RUNNING, msg_to_send
        #return ...
    
